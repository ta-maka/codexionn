#ifndef QUEUE_H
# define QUEUE_H

# include "codexion.h"

void		queue_init(t_queue *queue);
void		queue_destroy(t_queue *queue);

int			queue_push(t_queue *queue, t_coder *coder);
t_coder		*queue_pop(t_queue *queue);

#endif
