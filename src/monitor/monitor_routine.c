#include "monitor.h"
#include "simulation.h"
#include "time_utils.h"

void	*monitor_routine(void *arg)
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
		if (monitor_check_burnout(sim))
		{
			pthread_mutex_unlock(&sim->mutex);
			simulation_stop(sim);
			break ;
		}
		if (monitor_check_completion(sim))
		{
			pthread_mutex_unlock(&sim->mutex);
			simulation_stop(sim);
			break ;
		}
		pthread_mutex_unlock(&sim->mutex);
		time_sleep_ms(1);
	}
	return (NULL);
}
