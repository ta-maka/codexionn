#include "simulation.h"
#include "queue.h"
#include "dongle.h"

// mirror image of simulation_init; safe on ANY partial-init failure
// because memset() left every "*_ready" flag / pointer at 0/NULL
void	simulation_destroy(t_simulation *sim)
{
	if (sim->dongles) // only if the array itself was allocated
		dongles_destroy(sim);
	queue_destroy(&sim->heap);   // safe even if never init'd (free(NULL))
	free(sim->coders);
	sim->coders = NULL;          // defensive: guards against double free
	if (sim->state_ready)        // state_lock was really init'd
	{
		if (sim->cond_ready)     // cond destroyed BEFORE its mutex
			pthread_cond_destroy(&sim->state_cond);
		pthread_mutex_destroy(&sim->state_lock);
	}
	if (sim->print_ready)        // print_lock was really init'd
		pthread_mutex_destroy(&sim->print_lock);
}
