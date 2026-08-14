#include "coder.h"

int	coder_wait(t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->mutex);
	while (!coder->granted && !sim->stop
		&& coder->state != CODER_BURNED_OUT)
		pthread_cond_wait(&sim->state_cond, &sim->mutex);
	if (sim->stop || coder->state == CODER_BURNED_OUT)
	{
		coder->waiting = 0;
		pthread_mutex_unlock(&sim->mutex);
		return (1);
	}
	coder->state = CODER_COMPILING;
	pthread_mutex_unlock(&sim->mutex);
	return (0);
}
