#include "manager.h"
#include "dongle.h"
#include "time_utils.h"

void	manager_update_dongles(t_simulation *sim)
{
	int		i;
	long	now;

	now = time_now_ms();
	i = 0;
	while (i < sim->dongle_count)
	{
		if (sim->dongles[i].state == DONGLE_COOLDOWN
			&& now >= sim->dongles[i].available_at)
		{
			sim->dongles[i].state = DONGLE_AVAILABLE;
			sim->dongles[i].available_at = 0;
		}
		i++;
	}
}
