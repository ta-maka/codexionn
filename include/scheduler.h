#ifndef SCHEDULER_H
# define SCHEDULER_H
# include "codexion.h"
int	scheduler_insert(t_simulation *sim, t_coder *coder);
int	scheduler_best_eligible(t_simulation *sim, long now);
int	scheduler_higher(t_simulation *sim, t_coder *a, t_coder *b);
#endif
