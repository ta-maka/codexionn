#include "manager.h"
#include "scheduler.h"
#include "queue.h"
#include "dongle.h"
#include "time_utils.h"

// scan every dongle; find the soonest available_at among the ones that
// are currently unowned but still cooling down
static long	next_cooldown(t_simulation *sim, long now)
{
	long	next;
	int		i;

	next = 0; // 0 == "no relevant cooldown found yet"
	i = 0;
	while (i < sim->config.coders)
	{
		if (sim->dongles[i].owner_id == 0            // nobody holds it
			&& sim->dongles[i].available_at > now     // still cooling down
			&& (!next || sim->dongles[i].available_at < next)) // earliest so far
			next = sim->dongles[i].available_at;
		i++;
	}
	return (next);
}

// sleep until either new work arrives, or the next dongle cooldown ends
static void	wait_for_work(t_simulation *sim, long now)
{
	struct timespec	deadline;
	long			next;
	long			delay;

	next = next_cooldown(sim, now);
	if (!next || clock_gettime(CLOCK_REALTIME, &deadline) != 0)
	{
		// nothing time-based pending: sleep until broadcast only
		pthread_cond_wait(&sim->state_cond, &sim->state_lock);
		return ;
	}
	// convert the relative delay (computed with the monotonic clock)
	// into an ABSOLUTE deadline on CLOCK_REALTIME, which is what
	// pthread_cond_timedwait actually expects by default
	delay = next - now;
	deadline.tv_sec += delay / 1000;
	deadline.tv_nsec += (delay % 1000) * 1000000L;
	if (deadline.tv_nsec >= 1000000000L) // carry overflow into seconds
	{
		deadline.tv_sec++;
		deadline.tv_nsec -= 1000000000L;
	}
	pthread_cond_timedwait(&sim->state_cond, &sim->state_lock, &deadline);
}

// the ONLY place dongles are actually granted; always called with
// state_lock already held by the caller (coder or manager thread)
void	manager_dispatch(t_simulation *sim)
{
	t_coder	*coder;
	int		index;
	long	now;
	
	now = time_now_ms();
	index = scheduler_best_eligible(sim, now); // best eligible coder right now, or -1
	while (index >= 0)
	{
		coder = sim->heap.items[index];
		if (dongles_grant(sim, coder, now)) // try the actual atomic grant
			break ; // shouldn't normally fail here, but bail safely if it does
		queue_remove(sim, index);   // take this coder out of the heap entirely
		coder->queued = 0;          // no longer "waiting"
		coder->granted = 1;         // this is exactly what request()'s wait checks
		coder->state = CODER_GRANTED;
		pthread_cond_broadcast(&sim->state_cond); // wake that specific coder thread
		// loop again: another different coder might ALSO be free right now
		index = scheduler_best_eligible(sim, now);
	}
}

void	*manager_routine(void *arg)
{
	t_simulation	*sim;
	long			now;

	sim = arg;
	pthread_mutex_lock(&sim->state_lock); // held for the whole loop, except while sleeping
	while (!sim->stop)
	{
		now = time_now_ms();
		manager_dispatch(sim); // grant everything currently possible
		wait_for_work(sim, now); // releases lock while sleeping, reacquires after
	}
	pthread_mutex_unlock(&sim->state_lock);
	return (NULL);
}
