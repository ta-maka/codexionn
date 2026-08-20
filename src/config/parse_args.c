#include "config.h"

// hand-rolled number parser: rejects garbage instead of silently
// treating it as 0 like atoi() would
static int	parse_number(const char *text, long *value)
{
	long	number;
	int		i;

	if (!text || !*text) // empty/NULL string -> invalid
		return (1);
	number = 0;
	i = 0;
	while (text[i])
	{
		// reject non-digit chars, and reject if next digit would overflow
		if (text[i] < '0' || text[i] > '9'
			|| number > (LONG_MAX - (text[i] - '0')) / 10)
			return (1);
		number = number * 10 + text[i++] - '0'; // shift left, add digit
	}
	*value = number; // only written once fully validated
	return (0);
}

// same idea, but result fits an int (coders, required); 0 rejected too
static int	parse_int(const char *text, int *value)
{
	long	number;

	if (parse_number(text, &number) || number > INT_MAX || number == 0)
		return (1);
	*value = (int)number;
	return (0);
}

int	parse_args(int argc, char **argv, t_config *config)
{
	// argc must be exactly 9: program name + 8 required args
	if (argc != 9 || parse_int(argv[1], &config->coders)      // [1] coders
		|| parse_number(argv[2], &config->burnout)             // [2] burnout ms
		|| parse_number(argv[3], &config->compile)              // [3] compile ms
		|| parse_number(argv[4], &config->debug)                // [4] debug ms
		|| parse_number(argv[5], &config->refactor)             // [5] refactor ms
		|| parse_int(argv[6], &config->required)                // [6] required compiles
		|| parse_number(argv[7], &config->cooldown))            // [7] dongle cooldown ms
		return (1);
	// reject 0-duration values, and cap each so later ADDITIONS
	// (e.g. now + duration) can never silently overflow a long
	if (config->burnout == 0 || config->compile == 0 || config->debug == 0
		|| config->refactor == 0 || config->burnout > LONG_MAX / 4
		|| config->compile > LONG_MAX / 4 || config->debug > LONG_MAX / 4
		|| config->refactor > LONG_MAX / 4 || config->cooldown > LONG_MAX / 4)
		return (1);
	// [8] scheduler name -> enum
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = CODEXION_SCHED_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = CODEXION_SCHED_EDF;
	else
		return (1); // unknown scheduler name
	return (0);
}
