#include "simulation.h"

// the only external entry point that forces stop=1 (the monitor thread
// also sets sim->stop directly, under the same lock, on burnout/completion)
void	simulation_stop(t_simulation *sim)
{
	pthread_mutex_lock(&sim->state_lock);     // protects sim->stop
	sim->stop = 1;                            // shared flag, write under lock
	pthread_cond_broadcast(&sim->state_cond); // wake EVERY waiter (coders + manager)
	pthread_mutex_unlock(&sim->state_lock);
}
