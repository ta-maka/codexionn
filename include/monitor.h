#ifndef MONITOR_H
# define MONITOR_H

# include "codexion.h"

void	*monitor_routine(void *arg);

int		monitor_check_burnout(t_simulation *sim);
int		monitor_check_completion(t_simulation *sim);

#endif
