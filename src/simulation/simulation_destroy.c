#include "simulation.h"
#include "queue.h"
#include "dongle.h"

void	simulation_destroy(t_simulation *sim)
{
	if (!sim)
		return ;
	dongles_destroy(sim);
	queue_destroy(&sim->queue);
	free(sim->coders);
	sim->coders = NULL;
	if (sim->state_cond_initialized)
		pthread_cond_destroy(&sim->state_cond);
	if (sim->queue_cond_initialized)
		pthread_cond_destroy(&sim->queue_cond);
	if (sim->mutex_initialized)
		pthread_mutex_destroy(&sim->mutex);
	sim->state_cond_initialized = 0;
	sim->queue_cond_initialized = 0;
	sim->mutex_initialized = 0;
}
