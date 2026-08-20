#ifndef TIME_UTILS_H
# define TIME_UTILS_H
# include "codexion.h"
long	time_now_ms(void);
int	wait_until_or_stop(t_simulation *sim, long monotonic_deadline);
void	log_status(t_simulation *sim, long when, int id, const char *status);
void	log_compile_start(t_simulation *sim, long when, int id);
#endif
