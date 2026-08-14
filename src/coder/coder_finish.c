#include "coder.h"
#include "dongle.h"
#include "time_utils.h"

void	coder_finish_cycle(t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->mutex);
	dongle_release(sim, coder);
	coder->last_activity = time_now_ms();
	coder->deadline = coder->last_activity
		+ sim->config.time_to_burnout;
	if (coder->compile_count
		>= sim->config.number_of_compiles_required)
		coder->state = CODER_FINISHED;
	pthread_cond_broadcast(&sim->queue_cond);
	pthread_cond_broadcast(&sim->state_cond);
	pthread_mutex_unlock(&sim->mutex);
}
