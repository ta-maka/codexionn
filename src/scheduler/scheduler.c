#include "scheduler.h"
#include "queue.h"


int	scheduler_insert(t_simulation *sim, t_coder *coder)
{
	if (sim->config.scheduler == CODEXION_SCHED_FIFO)
		return (scheduler_fifo_insert(&sim->queue, coder));
	return (scheduler_edf_insert(&sim->queue, coder));
}

t_coder	*scheduler_select(t_simulation *sim)
{
	return (queue_pop(&sim->queue));
}
