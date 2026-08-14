#include "simulation.h"

void	simulation_stop(t_simulation *sim)
{
	pthread_mutex_lock(&sim->mutex);
	if (!sim->stop)
		sim->stop = 1;
	pthread_cond_broadcast(&sim->queue_cond);
	pthread_cond_broadcast(&sim->state_cond);
	pthread_mutex_unlock(&sim->mutex);
}
