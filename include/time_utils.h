#ifndef TIME_UTILS_H
# define TIME_UTILS_H

# include <time.h>
# include <errno.h>


long	time_now_ms(void);
void	time_sleep_ms(long milliseconds);

#endif
