#include "monitor.h"

int	monitor_check_completion(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (sim->coders[i].compile_count
			< sim->config.number_of_compiles_required)
			return (0);
		i++;
	}
	return (1);
}
