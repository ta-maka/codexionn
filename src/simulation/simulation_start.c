#include "simulation.h"
#include "coder.h"
#include "manager.h"
#include "monitor.h"
#include "scheduler.h"
#include "time_utils.h"

static void	join_threads(t_simulation *sim)
{
	int	i;

	// only join threads that ACTUALLY got created (tracked by counters),
	// never a pthread_t that pthread_create never filled in
	i = 0;
	while (i < sim->coders_created)
		pthread_join(sim->coders[i++].thread, NULL);
	if (sim->manager_created)
		pthread_join(sim->manager_thread, NULL);
	if (sim->monitor_created)
		pthread_join(sim->monitor_thread, NULL);
}

// pushes EVERY coder onto the scheduler heap before any thread exists.
// runs single-threaded (no lock needed: nothing else can be running yet),
// so the very first dispatch pass below sees the FULL population of N
// coders at once, instead of coders trickling in one pthread_create at
// a time and the manager making early decisions on partial information
static void	preenqueue_all(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coders)
	{
		scheduler_insert(sim, &sim->coders[i]); // stamps arrival/sequence, pushes onto heap
		sim->coders[i].queued = 1;
		sim->coders[i].pre_enqueued = 1; // tells request() to skip its own insert
		i++;
	}
	manager_dispatch(sim); // ONE pass, against the complete queue, grants whoever's eligible now
}

int	simulation_start(t_simulation *sim)
{
	int	i;

	preenqueue_all(sim); // step 1: everyone in the queue, one dispatch pass
	// step 2: NOW start the clock -- only after the full population is
	// known and the initial dispatch decisions are already made, so no
	// coder's burnout window is shortened by how long thread creation
	// itself takes, or by dispatch decisions made on partial information
	sim->start_time = time_now_ms();
	i = 0;
	while (i < sim->config.coders)
		sim->coders[i++].last_compile_start = sim->start_time;
	// step 3: spawn one thread per coder (some may already be granted)
	i = 0;
	while (i < sim->config.coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL, coder_routine,
				&sim->coders[i]))
			// creation failed: tell every thread already running to
			// stop, then join whatever partial set exists
			return (simulation_stop(sim), join_threads(sim), 1);
		sim->coders_created++; // one at a time, right after success
		i++;
	}
	// spawn the manager (grants dongles)
	if (pthread_create(&sim->manager_thread, NULL, manager_routine, sim))
		return (simulation_stop(sim), join_threads(sim), 1);
	sim->manager_created = 1;
	// spawn the monitor (watches burnout deadlines / completion)
	if (pthread_create(&sim->monitor_thread, NULL, monitor_routine, sim))
		return (simulation_stop(sim), join_threads(sim), 1);
	sim->monitor_created = 1;
	// block here until every thread above has returned
	join_threads(sim);
	return (0);
}
