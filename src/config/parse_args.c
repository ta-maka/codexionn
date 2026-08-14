#include "config.h"

static int	parse_positive_number(const char *str, long *result)
{
	long	value;
	int		i;

	if (!str || !*str)
		return (1);
	value = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (1);
		if (value > (LONG_MAX - (str[i] - '0')) / 10)
			return (1);
		value = value * 10 + (str[i] - '0');
		i++;
	}
	*result = value;
	return (0);
}

int	parse_args(int argc, char **argv, t_config *config)
{
	long	value;

	if (argc != 9)
		return (1);
	if (parse_positive_number(argv[1], &value) != 0)
		return (1);
	if (value > INT_MAX)
		return (1);
	config->number_of_coders = (int)value;
	if (parse_positive_number(argv[2], &config->time_to_burnout) != 0)
		return (1);
	if (parse_positive_number(argv[3], &config->time_to_compile) != 0)
		return (1);
	if (parse_positive_number(argv[4], &config->time_to_debug) != 0)
		return (1);
	if (parse_positive_number(argv[5], &config->time_to_refactor) != 0)
		return (1);
	if (parse_positive_number(argv[6], &value) != 0)
		return (1);
	if (value > INT_MAX)
		return (1);
	config->number_of_compiles_required = (int)value;
	if (parse_positive_number(argv[7], &config->dongle_cooldown) != 0)
		return (1);
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = CODEXION_SCHED_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = CODEXION_SCHED_EDF;
	else
		return (1);
	return (0);
}
