#ifndef QUEUE_H
# define QUEUE_H
# include "codexion.h"
int	queue_init(t_queue *heap, int capacity);
void	queue_destroy(t_queue *heap);
int	queue_push(t_simulation *sim, t_coder *coder);
t_coder	*queue_peek(t_queue *heap);
t_coder	*queue_remove(t_simulation *sim, int index);
#endif
