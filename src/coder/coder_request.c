#include "coder.h"
#include "scheduler.h"

int	coder_request(t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->mutex);
	if (sim->stop || coder->state == CODER_BURNED_OUT
		|| coder->state == CODER_FINISHED)
	{
		pthread_mutex_unlock(&sim->mutex);
		return (1);
	}
	coder->waiting = 1;
	coder->granted = 0;
	if (scheduler_insert(sim, coder) != 0)
	{
		coder->waiting = 0;
		pthread_mutex_unlock(&sim->mutex);
		return (1);
	}
	pthread_cond_signal(&sim->queue_cond);
	pthread_mutex_unlock(&sim->mutex);
	return (0);
}
