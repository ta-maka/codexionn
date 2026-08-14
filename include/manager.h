#ifndef MANAGER_H
# define MANAGER_H

# include "codexion.h"

void	*manager_routine(void *arg);

int		manager_dispatch(t_simulation *sim);
void	manager_update_dongles(t_simulation *sim);

#endif
