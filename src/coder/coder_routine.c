#include "coder.h"
#include "scheduler.h"
#include "dongle.h"
#include "manager.h"
#include "time_utils.h"

// enqueue this coder and block until the manager grants both dongles
static int	request(t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_lock); // protects heap + coder state
	if (sim->stop) // bail out early if the sim is already ending
	{
		pthread_mutex_unlock(&sim->state_lock);
		return (1);
	}
	if (coder->pre_enqueued)
	{
		// this coder was already pushed onto the heap (and already
		// covered by one dispatch pass) by simulation_start(), before
		// any thread existed -- skip inserting again, just consume
		// the flag so every LATER cycle uses the normal path below
		coder->pre_enqueued = 0;
	}
	else
	{
		if (scheduler_insert(sim, coder)) // heap full (shouldn't happen)
		{
			pthread_mutex_unlock(&sim->state_lock);
			return (1);
		}
		coder->queued = 1;             // shared flag: this coder is now in the heap
		coder->state = CODER_WAITING;  // shared field, written under lock
		manager_dispatch(sim);         // try to grant right away, don't wait for manager thread
		pthread_cond_broadcast(&sim->state_cond); // wake manager in case it's asleep
	}
	// block until OUR grant specifically; loop because broadcast wakes
	// every waiter, and a wakeup could also be spurious
	while (!coder->granted && !sim->stop)
		pthread_cond_wait(&sim->state_cond, &sim->state_lock);
	if (sim->stop) // woken because sim is ending, not because we were granted
	{
		pthread_mutex_unlock(&sim->state_lock);
		return (1);
	}
	coder->granted = 0; // consume the flag so it can't be misread next cycle
	coder->state = CODER_COMPILING;
	// stamp the exact instant compiling begins; this is what the
	// monitor thread later compares against burnout
	coder->last_compile_start = time_now_ms();
	coder->compile_count++; // shared counter, written under lock
	pthread_cond_broadcast(&sim->state_cond); // announce the state change
	pthread_mutex_unlock(&sim->state_lock);
	log_compile_start(sim, coder->last_compile_start, coder->id); // I/O outside the lock
	return (0);
}

// shared body for BOTH the debugging and refactoring phases (no dongle involved)
static int	phase(t_coder *coder, t_coder_state state, const char *message,
		long duration)
{
	t_simulation	*sim;
	long			end;
	long			start;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_lock); // protects coder->state
	if (sim->stop) // don't start a new phase if we're already ending
	{
		pthread_mutex_unlock(&sim->state_lock);
		return (1);
	}
	start = time_now_ms();      // when this phase actually begins
	end = start + duration;     // when it should end
	coder->state = state;       // shared field, written under lock
	pthread_cond_broadcast(&sim->state_cond); // publish new state to observers
	pthread_mutex_unlock(&sim->state_lock);
	log_status(sim, start, coder->id, message); // I/O outside the lock
	return (wait_until_or_stop(sim, end)); // sleep, but wake early if stop fires
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_simulation	*sim;
	int		done;

	coder = arg;
	sim = coder->sim;
	while (!request(coder)) // request() fails only when sim->stop fired
	{
		// "compiling" = simply holding the dongles for `compile` ms
		if (wait_until_or_stop(sim, coder->last_compile_start
				+ sim->config.compile))
			break ; // stop fired mid-compile
		pthread_mutex_lock(&sim->state_lock); // protects dongles + heap
		dongles_release(sim, coder); // give both dongles back, start cooldown
		manager_dispatch(sim);       // let other queued coders try to grab them now
		pthread_cond_broadcast(&sim->state_cond); // wake anyone waiting on those dongles
		pthread_mutex_unlock(&sim->state_lock);
		// debug, then refactor; neither needs a dongle
		if (phase(coder, CODER_DEBUGGING, "is debugging", sim->config.debug)
			|| phase(coder, CODER_REFACTORING, "is refactoring",
				sim->config.refactor))
			break ; // stop fired during either phase
		done = 0;
		pthread_mutex_lock(&sim->state_lock); // protects compile_count / state
		if (coder->compile_count >= sim->config.required) // full cycle count reached
		{
			coder->state = CODER_FINISHED;
			done = 1;
		}
		pthread_cond_broadcast(&sim->state_cond);
		pthread_mutex_unlock(&sim->state_lock);
		if (done)
			break ; // this coder is done, exit the loop / thread
	}
	return (NULL);
}
