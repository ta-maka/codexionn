#include "manager.h"
#include "dongle.h"
#include "scheduler.h"
#include "time_utils.h"

void	*manager_routine(void *arg)
{
	t_simulation	*sim;

	sim = (t_simulation *)arg;
	while (1)
	{
		pthread_mutex_lock(&sim->mutex);
		if (sim->stop)
		{
			pthread_mutex_unlock(&sim->mutex);
			break ;
		}
		manager_update_dongles(sim);
		if (manager_dispatch(sim) != 0)
		{
			pthread_mutex_unlock(&sim->mutex);
			break ;
		}
		if (sim->queue.size == 0)
			pthread_cond_wait(&sim->queue_cond, &sim->mutex);
		else if (sim->dongle_count > 0)
			pthread_cond_wait(&sim->state_cond, &sim->mutex);
		pthread_mutex_unlock(&sim->mutex);
	}
	return (NULL);
}
