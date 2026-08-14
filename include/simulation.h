#ifndef SIMULATION_H
# define SIMULATION_H

# include "codexion.h"

int		simulation_init(t_simulation *sim, int argc, char **argv);
int		simulation_start(t_simulation *sim);
void	simulation_stop(t_simulation *sim);
void	simulation_destroy(t_simulation *sim);

#endif
