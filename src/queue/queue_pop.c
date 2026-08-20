#include "queue.h"
#include "scheduler.h"

// peek at the heap root without removing it (declared for API
// completeness; not actually called by the current dispatch logic)
t_coder	*queue_peek(t_queue *heap)
{
	if (heap->size == 0)
		return (NULL);
	return (heap->items[0]);
}

// restore heap order downward after a swap-in from queue_remove
static void	sift_down(t_simulation *sim, int index)
{
	t_queue	*heap;
	t_coder	*swap;
	int		child;

	heap = &sim->heap;
	while (index * 2 + 1 < heap->size) // while a left child exists
	{
		child = index * 2 + 1;
		// if a right child also exists and outranks the left, use it
		if (child + 1 < heap->size && scheduler_higher(sim,
				heap->items[child + 1], heap->items[child]))
			child++;
		if (!scheduler_higher(sim, heap->items[child], heap->items[index]))
			break ; // neither child outranks us, stop
		swap = heap->items[index];
		heap->items[index] = heap->items[child];
		heap->items[child] = swap;
		index = child; // continue checking from the new position
	}
}

// restore heap order upward after a swap-in from queue_remove
static void	sift_up(t_simulation *sim, int index)
{
	t_coder	*swap;
	int		parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (!scheduler_higher(sim, sim->heap.items[index],
				sim->heap.items[parent]))
			break ; // no longer outrank our parent, stop
		swap = sim->heap.items[index];
		sim->heap.items[index] = sim->heap.items[parent];
		sim->heap.items[parent] = swap;
		index = parent;
	}
}

// remove the element at an ARBITRARY index (the manager removes
// whichever coder scheduler_best_eligible picked, not necessarily root)
t_coder	*queue_remove(t_simulation *sim, int index)
{
	t_queue	*heap;
	t_coder	*coder;

	heap = &sim->heap;
	if (index < 0 || index >= heap->size)
		return (NULL);
	coder = heap->items[index];               // save it, to return
	heap->items[index] = heap->items[heap->size - 1]; // move last element into the hole
	heap->size--;
	if (index < heap->size) // only if we didn't remove the very last slot
	{
		// the moved element might now belong higher OR lower: check which
		if (index > 0 && scheduler_higher(sim, heap->items[index],
				heap->items[(index - 1) / 2]))
			sift_up(sim, index);
		else
			sift_down(sim, index);
	}
	return (coder);
}
