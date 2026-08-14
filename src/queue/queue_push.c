#include "queue.h"

int	queue_push(t_queue *queue, t_coder *coder)
{
	t_queue_node	*node;

	node = malloc(sizeof(*node));
	if (!node)
		return (1);
	node->coder = coder;
	node->next = NULL;
	if (!queue->head)
		queue->head = node;
	else
		queue->tail->next = node;
	queue->tail = node;
	queue->size++;
	return (0);
}
