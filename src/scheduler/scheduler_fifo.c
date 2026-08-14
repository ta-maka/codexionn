#include "scheduler.h"
#include "queue.h"

int	scheduler_fifo_insert(t_queue *queue, t_coder *coder)
{
	return (queue_push(queue, coder));
}

