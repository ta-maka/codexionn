#include "simulation.h"
#include "coder.h"
#include "manager.h"
#include "monitor.h"
#include "time_utils.h"


static void	stop_created_threads(t_simulation *sim)
{
	int	i;

	simulation_stop(sim);
	i = 0;
	while (i < sim->coders_created)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	if (sim->manager_created)
		pthread_join(sim->manager_thread, NULL);
	if (sim->monitor_created)
		pthread_join(sim->monitor_thread, NULL);
}

int	simulation_start(t_simulation *sim)
{
	int	i;

	sim->start_time = time_now_ms();
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			stop_created_threads(sim);
			return (1);
		}
		sim->coders_created++;
		i++;
	}
	if (pthread_create(&sim->manager_thread, NULL,
			manager_routine, sim) != 0)
	{
		stop_created_threads(sim);
		return (1);
	}
	sim->manager_created = 1;
	if (pthread_create(&sim->monitor_thread, NULL,
			monitor_routine, sim) != 0)
	{
		stop_created_threads(sim);
		return (1);
	}
	sim->monitor_created = 1;
	i = 0;
	while (i < sim->coders_created)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(sim->manager_thread, NULL);
	pthread_join(sim->monitor_thread, NULL);
	return (0);
}
