#include "manager.h"
#include "scheduler.h"
#include "dongle.h"

int	manager_dispatch(t_simulation *sim)
{
	t_coder	*coder;

	if (sim->queue.size == 0)
		return (0);
	if (dongle_acquire(sim, sim->queue.head->coder) != 0)
		return (0);
	coder = scheduler_select(sim);
	if (!coder)
		return (1);
	coder->waiting = 0;
	pthread_cond_broadcast(&sim->state_cond);
	return (0);
}
