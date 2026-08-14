#include "config.h"

int	validate_config(const t_config *config)
{
	if (config->number_of_coders <= 0)
		return (1);
	if (config->time_to_burnout <= 0)
		return (1);
	if (config->time_to_compile <= 0)
		return (1);
	if (config->time_to_debug <= 0)
		return (1);
	if (config->time_to_refactor <= 0)
		return (1);
	if (config->number_of_compiles_required <= 0)
		return (1);
	if (config->dongle_cooldown < 0)
		return (1);
	if (config->scheduler != CODEXION_SCHED_FIFO
		&& config->scheduler != CODEXION_SCHED_EDF)
		return (1);
	return (0);
}
