#include "queue.h"

void	queue_init(t_queue *queue)
{
	queue->head = NULL;
	queue->tail = NULL;
	queue->size = 0;
}
