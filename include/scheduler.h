#ifndef SCHEDULER_H
# define SCHEDULER_H

# include "codexion.h"

int		scheduler_insert(t_simulation *sim, t_coder *coder);
t_coder	*scheduler_select(t_simulation *sim);

int		scheduler_fifo_insert(t_queue *queue, t_coder *coder);
int		scheduler_edf_insert(t_queue *queue, t_coder *coder);

#endif
