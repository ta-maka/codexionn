#include "dongle.h"

// destroys only the mutexes that were ACTUALLY created (dongles_ready
// tracks that count, so a partial dongles_init failure is handled safely)
void	dongles_destroy(t_simulation *sim)
{
	while (sim->dongles_ready > 0)
		pthread_mutex_destroy(&sim->dongles[--sim->dongles_ready].mutex);
	free(sim->dongles);
	sim->dongles = NULL;
}
