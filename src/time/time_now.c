#include "time_utils.h"

// monotonic clock: never jumps backward, used for ALL elapsed-time math
// in the program (durations, deadlines, comparisons)
long	time_now_ms(void)
{
	struct timespec	ts;

	if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
		return (0); // fallback: treat as t=0 rather than crash
	return (ts.tv_sec * 1000L + ts.tv_nsec / 1000000L); // sec+nsec -> ms
}

void	log_status(t_simulation *sim, long when, int id, const char *status)
{
	pthread_mutex_lock(&sim->print_lock); // protects stdout line ordering
	printf("%ld %d %s\n", when - sim->start_time, id, status); // relative time
	pthread_mutex_unlock(&sim->print_lock);
}

void	log_compile_start(t_simulation *sim, long when, int id)
{
	pthread_mutex_lock(&sim->print_lock); // protects stdout line ordering
	when -= sim->start_time; // convert to relative (t=0) timestamp
	printf("%ld %d has taken a dongle\n", when, id);
	printf("%ld %d has taken a dongle\n", when, id); // BUG: duplicate print
	printf("%ld %d is compiling\n", when, id);
	pthread_mutex_unlock(&sim->print_lock);
}
