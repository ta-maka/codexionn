NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
CPPFLAGS = -Iinclude

SRC = src/main.c \
	src/config/parse_args.c \
	src/config/validate_args.c \
	src/simulation/simulation_init.c \
	src/simulation/simulation_start.c \
	src/simulation/simulation_stop.c \
	src/simulation/simulation_destroy.c \
	src/coder/coder_routine.c \
	src/coder/coder_request.c \
	src/coder/coder_wait.c \
	src/coder/coder_compile.c \
	src/coder/coder_debug.c \
	src/coder/coder_refactor.c \
	src/coder/coder_finish.c \
	src/manager/manager_routine.c \
	src/manager/manager_dispatch.c \
	src/manager/manager_dongles.c \
	src/monitor/monitor_routine.c \
	src/monitor/monitor_burnout.c \
	src/monitor/monitor_completion.c \
	src/queue/queue_init.c \
	src/queue/queue_push.c \
	src/queue/queue_pop.c \
	src/queue/queue_destroy.c \
	src/scheduler/scheduler.c \
	src/scheduler/scheduler_fifo.c \
	src/scheduler/scheduler_edf.c \
	src/dongle/dongle_init.c \
	src/dongle/dongle_acquire.c \
	src/dongle/dongle_release.c \
	src/dongle/dongle_destroy.c \
	src/time/time_now.c \
	src/time/time_sleep.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
