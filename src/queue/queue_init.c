#include "queue.h"

// backing array sized once, capacity == number of coders (never grows,
// since at most one entry per coder can ever be queued at a time)
int	queue_init(t_queue *heap, int capacity)
{
	heap->items = malloc(sizeof(*heap->items) * capacity);
	if (!heap->items)
		return (1);
	heap->size = 0;
	heap->capacity = capacity;
	return (0);
}
