#include "simulation.h"
#include "config.h"
#include "queue.h"
#include "dongle.h"
#include "time_utils.h"

static void	init_flags(t_simulation *sim)
{
	sim->mutex_initialized = 0;
	sim->queue_cond_initialized = 0;
	sim->state_cond_initialized = 0;
	sim->coders_created = 0;
	sim->manager_created = 0;
	sim->monitor_created = 0;
	sim->stop = 0;
	sim->finished_coders = 0;
}

static void	init_coder(t_coder *coder, int id, t_simulation *sim)
{
	coder->id = id;
	coder->state = CODER_WAITING;
	coder->last_activity = sim->start_time;
	coder->deadline = sim->start_time
		+ sim->config.time_to_burnout;
	coder->compile_count = 0;
	coder->waiting = 0;
	coder->granted = 0;
	coder->dongle_id = 0;
	coder->sim = sim;
}

static int	init_coders(t_simulation *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder)
			* sim->config.number_of_coders);
	if (!sim->coders)
		return (1);
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		init_coder(&sim->coders[i], i + 1, sim);
		i++;
	}
	return (0);
}

static int	init_sync(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->mutex, NULL) != 0)
		return (1);
	sim->mutex_initialized = 1;
	if (pthread_cond_init(&sim->queue_cond, NULL) != 0)
		return (1);
	sim->queue_cond_initialized = 1;
	if (pthread_cond_init(&sim->state_cond, NULL) != 0)
		return (1);
	sim->state_cond_initialized = 1;
	return (0);
}

int	simulation_init(t_simulation *sim, int argc, char **argv)
{
	memset(sim, 0, sizeof(*sim));
	init_flags(sim);
	if (parse_args(argc, argv, &sim->config) != 0)
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (validate_config(&sim->config) != 0)
	{
		fprintf(stderr, "Error: invalid configuration\n");
		return (1);
	}
	sim->start_time = time_now_ms();
	queue_init(&sim->queue);
	if (init_sync(sim) != 0)
	{
		fprintf(stderr, "Error: synchronization initialization failed\n");
		simulation_destroy(sim);
		return (1);
	}
	if (init_coders(sim) != 0)
	{
		fprintf(stderr, "Error: coder allocation failed\n");
		simulation_destroy(sim);
		return (1);
	}
	if (dongles_init(sim) != 0)
	{
		fprintf(stderr, "Error: dongle allocation failed\n");
		simulation_destroy(sim);
		return (1);
	}
	return (0);
}
