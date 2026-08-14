#ifndef CODER_H
# define CODER_H

# include "codexion.h"

void	*coder_routine(void *arg);

int		coder_request(t_coder *coder);
int		coder_wait(t_coder *coder);

int		coder_compile(t_coder *coder);
int		coder_debug(t_coder *coder);
int		coder_refactor(t_coder *coder);

void	coder_finish_cycle(t_coder *coder);

#endif
