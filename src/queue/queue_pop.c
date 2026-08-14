#include "queue.h"

t_coder	*queue_pop(t_queue *queue)
{
	t_queue_node	*node;
	t_coder			*coder;

	if (!queue->head)
		return (NULL);
	node = queue->head;
	queue->head = node->next;
	if (!queue->head)
		queue->tail = NULL;
	queue->size--;
	coder = node->coder;
	free(node);
	return (coder);
}
