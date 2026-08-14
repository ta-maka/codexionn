#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <limits.h>
# include <errno.h>
# include <time.h>

# define CODEXION_SCHED_FIFO 0
# define CODEXION_SCHED_EDF  1

/*
 * Temporary project rule.
 * Change this constant if the subject specifies another
 * number of dongles.
 */
# define CODEXION_DONGLE_COUNT 2

typedef enum e_coder_state
{
	CODER_WAITING,
	CODER_COMPILING,
	CODER_DEBUGGING,
	CODER_REFACTORING,
	CODER_BURNED_OUT,
	CODER_FINISHED
}	t_coder_state;

typedef enum e_dongle_state
{
	DONGLE_AVAILABLE,
	DONGLE_IN_USE,
	DONGLE_COOLDOWN
}	t_dongle_state;

typedef struct s_config
{
	int		number_of_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		number_of_compiles_required;
	long	dongle_cooldown;
	int		scheduler;
}	t_config;

typedef struct s_coder
{
	int					id;
	t_coder_state		state;

	long				last_activity;
	long				deadline;

	int					compile_count;

	int					waiting;
	int					granted;

	int					dongle_id;

	pthread_t			thread;
	struct s_simulation	*sim;
}	t_coder;

typedef struct s_dongle
{
	int				id;
	t_dongle_state	state;
	long			available_at;
	t_coder			*owner;
}	t_dongle;

typedef struct s_queue_node
{
	t_coder				*coder;
	struct s_queue_node	*next;
}	t_queue_node;

typedef struct s_queue
{
	t_queue_node	*head;
	t_queue_node	*tail;
	int				size;
}	t_queue;

typedef struct s_simulation
{
	t_config			config;

	t_coder				*coders;
	t_dongle			*dongles;
	int					dongle_count;

	t_queue				queue;

	pthread_t			manager_thread;
	pthread_t			monitor_thread;

	pthread_mutex_t		mutex;
	pthread_cond_t		queue_cond;
	pthread_cond_t		state_cond;

	int					mutex_initialized;
	int					queue_cond_initialized;
	int					state_cond_initialized;

	int					coders_created;
	int					manager_created;
	int					monitor_created;

	int					stop;
	int					finished_coders;

	long				start_time;

}	t_simulation;

#endif
