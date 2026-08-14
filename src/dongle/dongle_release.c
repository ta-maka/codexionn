#include "dongle.h"
#include "time_utils.h"

void	dongle_release(t_simulation *sim, t_coder *coder)
{
	int	i;

	i = 0;
	while (i < sim->dongle_count)
	{
		if (sim->dongles[i].owner == coder)
		{
			sim->dongles[i].owner = NULL;
			sim->dongles[i].state = DONGLE_COOLDOWN;
			sim->dongles[i].available_at = time_now_ms()
				+ sim->config.dongle_cooldown;
			coder->dongle_id = 0;
			coder->granted = 0;
			return ;
		}
		i++;
	}
}
