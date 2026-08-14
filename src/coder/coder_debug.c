#include "coder.h"
#include "time_utils.h"

int	coder_debug(t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->mutex);
	if (sim->stop)
	{
		pthread_mutex_unlock(&sim->mutex);
		return (1);
	}
	coder->state = CODER_DEBUGGING;
	pthread_mutex_unlock(&sim->mutex);

	printf("coder %d: is debugging\n", coder->id);
	time_sleep_ms(sim->config.time_to_debug);

	pthread_mutex_lock(&sim->mutex);
	if (sim->stop)
	{
		pthread_mutex_unlock(&sim->mutex);
		return (1);
	}
	coder->last_activity = time_now_ms();
	coder->deadline = coder->last_activity
		+ sim->config.time_to_burnout;
	pthread_cond_broadcast(&sim->state_cond);
	pthread_mutex_unlock(&sim->mutex);
	return (0);
}
