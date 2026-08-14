#include "time_utils.h"

void	time_sleep_ms(long milliseconds)
{
	struct timespec	ts;

	if (milliseconds <= 0)
		return ;
	ts.tv_sec = milliseconds / 1000;
	ts.tv_nsec = (milliseconds % 1000) * 1000000L;
	while (nanosleep(&ts, &ts) != 0 && errno == EINTR)
		;
}
