#include "queue.h"

// only frees the pointer array itself; the t_coder structs it points
// to are owned by sim->coders and freed separately in simulation_destroy
void	queue_destroy(t_queue *heap)
{
	free(heap->items);
	heap->items = NULL;
	heap->size = 0;
	heap->capacity = 0;
}
