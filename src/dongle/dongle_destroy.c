#include "dongle.h"

void	dongles_destroy(t_simulation *sim)
{
	free(sim->dongles);
	sim->dongles = NULL;
	sim->dongle_count = 0;
}
