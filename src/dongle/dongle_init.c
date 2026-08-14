#include "dongle.h"

int	dongles_init(t_simulation *sim)
{
	int	i;

	sim->dongle_count = CODEXION_DONGLE_COUNT;
	sim->dongles = malloc(sizeof(t_dongle) * sim->dongle_count);
	if (!sim->dongles)
		return (1);
	i = 0;
	while (i < sim->dongle_count)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].state = DONGLE_AVAILABLE;
		sim->dongles[i].available_at = 0;
		sim->dongles[i].owner = NULL;
		i++;
	}
	return (0);
}
