#include "monitor.h"
#include "time_utils.h"

int	monitor_check_burnout(t_simulation *sim)
{
	int		i;
	long	now;

	now = time_now_ms();
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (sim->coders[i].state != CODER_FINISHED
			&& sim->coders[i].state != CODER_BURNED_OUT
			&& now - sim->coders[i].last_activity
			>= sim->config.time_to_burnout)
		{
			sim->coders[i].state = CODER_BURNED_OUT;
			printf("%ld %d burned out\n",
				now - sim->start_time,
				sim->coders[i].id);
			return (1);
		}
		i++;
	}
	return (0);
}
