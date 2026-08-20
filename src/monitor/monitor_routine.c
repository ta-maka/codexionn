#include "monitor.h"
#include "time_utils.h"

// true only if EVERY coder reached the required compile count
static int	completed(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coders)
	{
		if (sim->coders[i].compile_count < sim->config.required)
			return (0); // one coder is short -> not done yet
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_simulation	*sim;
	long			now;
	int				i;

	sim = arg;
	while (1)
	{
		pthread_mutex_lock(&sim->state_lock); // protects stop, coders[], burnout
		if (sim->stop) // someone else already ended the sim
		{
			pthread_mutex_unlock(&sim->state_lock);
			break ;
		}
		now = time_now_ms();
		// advance i while the CURRENT coder is still within its own
		// deadline; stops at the first one that has passed it
		
		i = 0;
		while (i < sim->config.coders && now < sim->coders[i].last_compile_start
			+ sim->config.burnout)
			i++;
		if (i < sim->config.coders && !completed(sim))
		{
			// a real offender was found, and the sim isn't ALSO
			// finishing successfully in this same tick -> burnout wins
			sim->coders[i].state = CODER_BURNED_OUT;
			sim->burnout = 1; // records WHY we stopped (failure)
			sim->stop = 1;
			log_status(sim, now, sim->coders[i].id, "burned out");
		}
		else if (completed(sim)) // no offender, and everyone's done
		{
			sim->stop = 1;
		}
		pthread_cond_broadcast(&sim->state_cond);
		pthread_mutex_unlock(&sim->state_lock);
		wait_until_or_stop(sim, time_now_ms() + 1);
		// poll again in ~1ms; interruptible early if stop fires meanwhile
	}
	return (NULL);
}
