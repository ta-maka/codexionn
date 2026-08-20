#ifndef DONGLE_H
# define DONGLE_H
# include "codexion.h"
int	dongles_init(t_simulation *sim);
void	dongles_destroy(t_simulation *sim);
int	dongles_grant(t_simulation *sim, t_coder *coder, long now);
void	dongles_release(t_simulation *sim, t_coder *coder);
#endif
