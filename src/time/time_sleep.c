#include "time_utils.h"

// sleep until monotonic_deadline, but wake up early if sim->stop fires
int	wait_until_or_stop(t_simulation *sim, long monotonic_deadline)
{
	struct timespec	deadline;
	int				result;
	long			milliseconds;

	milliseconds = monotonic_deadline - time_now_ms(); // relative delay left
	if (milliseconds < 0)
		milliseconds = 0; // deadline already passed: don't sleep at all
	if (clock_gettime(CLOCK_REALTIME, &deadline) != 0)
		return (1); // can't build a timed wait: treat as "stopped"
	// convert relative delay into an ABSOLUTE CLOCK_REALTIME deadline,
	// which is what pthread_cond_timedwait expects by default
	deadline.tv_sec += milliseconds / 1000;
	deadline.tv_nsec += (milliseconds % 1000) * 1000000L;
	if (deadline.tv_nsec >= 1000000000L) // carry overflow into seconds
	{
		deadline.tv_sec++;
		deadline.tv_nsec -= 1000000000L;
	}
	pthread_mutex_lock(&sim->state_lock); // protects sim->stop
	result = 0;
	// loop until either the real deadline hits, or stop fires;
	// re-checked each time to ignore spurious wakeups
	while (!sim->stop && result != ETIMEDOUT)
		result = pthread_cond_timedwait(&sim->state_cond, &sim->state_lock,
				&deadline);
	if (sim->stop) // woken because the sim is ending, not a normal timeout
	{
		pthread_mutex_unlock(&sim->state_lock);
		return (1);
	}
	pthread_mutex_unlock(&sim->state_lock);
	return (result != ETIMEDOUT); // 0 = normal timeout, 1 = anything else
}
