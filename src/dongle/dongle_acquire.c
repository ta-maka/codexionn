#include "dongle.h"

int	dongle_acquire(t_simulation *sim, t_coder *coder)
{
	int	i;

	i = 0;
	while (i < sim->dongle_count)
	{
		if (sim->dongles[i].state == DONGLE_AVAILABLE)
		{
			sim->dongles[i].state = DONGLE_IN_USE;
			sim->dongles[i].owner = coder;
			coder->dongle_id = sim->dongles[i].id;
			coder->granted = 1;
			return (0);
		}
		i++;
	}
	return (1);
}
