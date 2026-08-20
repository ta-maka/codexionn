#include "queue.h"
#include "scheduler.h"

// binary min-heap insert, ordered by scheduler_higher (FIFO or EDF)
int	queue_push(t_simulation *sim, t_coder *coder)
{
	t_queue	*heap;
	t_coder	*swap;
	int		index;
	int		parent;

	heap = &sim->heap;
	if (heap->size == heap->capacity) // should not happen in practice
		return (1);
	index = heap->size++;         // append at the end
	heap->items[index] = coder;
	// sift up: keep swapping with the parent while we outrank it
	while (index > 0)
	{
		parent = (index - 1) / 2; // standard array-heap parent formula
		if (!scheduler_higher(sim, heap->items[index], heap->items[parent]))
			break ; // we don't outrank our parent anymore, stop
		swap = heap->items[index];
		heap->items[index] = heap->items[parent];
		heap->items[parent] = swap;
		index = parent; // continue checking from the new position
	}
	return (0);
}
