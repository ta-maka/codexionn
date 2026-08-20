#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <limits.h>
# include <errno.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <time.h>

# define CODEXION_SCHED_FIFO 0
# define CODEXION_SCHED_EDF 1

typedef enum e_coder_state
{
	CODER_WAITING,
	CODER_GRANTED,
	CODER_COMPILING,
	CODER_DEBUGGING,
	CODER_REFACTORING,
	CODER_FINISHED,
	CODER_BURNED_OUT
}t_coder_state;

typedef struct s_config
{
	int		coders;
	long	burnout;
	long	compile;
	long	debug;
	long	refactor;
	int		required;
	long	cooldown;
	int		scheduler;
}t_config;

typedef struct s_dongle
{
	int			id;
	long			available_at;
	int			owner_id;
	pthread_mutex_t	mutex;
}t_dongle;

struct s_simulation;
typedef struct s_coder
{
	int				id;
	t_coder_state		state;
	long				last_compile_start;
	long				arrival;
	unsigned long		sequence;
	int				compile_count;
	int				queued;
	int				granted;
	int				pre_enqueued;
	pthread_t		thread;
	struct s_simulation	*sim;
}t_coder;

typedef struct s_queue
{
	t_coder	**items;
	int		size;
	int		capacity;
}t_queue;

typedef struct s_simulation
{
	t_config			config;
	t_coder				*coders;
	t_dongle			*dongles;
	t_queue				heap;
	long				start_time;
	unsigned long		next_sequence;
	int				stop;
	int				burnout;
	int				state_ready;
	int				cond_ready;
	int				print_ready;
	int				dongles_ready;
	int				coders_created;
	int				manager_created;
	int				monitor_created;
	pthread_t			manager_thread;
	pthread_t			monitor_thread;
	pthread_mutex_t		state_lock;
	pthread_mutex_t		print_lock;
	pthread_cond_t		state_cond;
	pthread_mutex_t sleep_lock;
	pthread_cond_t  sleep_cond;
}t_simulation;

#endif
