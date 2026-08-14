#include "queue.h"

void	queue_destroy(t_queue *queue)
{
	t_queue_node	*node;
	t_queue_node	*next;

	node = queue->head;
	while (node)
	{
		next = node->next;
		free(node);
		node = next;
	}
	queue->head = NULL;
	queue->tail = NULL;
	queue->size = 0;
}
