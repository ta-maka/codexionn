#include "scheduler.h"

int	scheduler_edf_insert(t_queue *queue, t_coder *coder)
{
	t_queue_node	*node;
	t_queue_node	*current;

	node = malloc(sizeof(*node));
	if (!node)
		return (1);
	node->coder = coder;
	node->next = NULL;
	if (!queue->head || coder->deadline < queue->head->coder->deadline)
	{
		node->next = queue->head;
		queue->head = node;
		if (!queue->tail)
			queue->tail = node;
		queue->size++;
		return (0);
	}
	current = queue->head;
	while (current->next
		&& current->next->coder->deadline <= coder->deadline)
		current = current->next;
	node->next = current->next;
	current->next = node;
	if (!node->next)
		queue->tail = node;
	queue->size++;
	return (0);
}
