#include "dongle.h"
#include "time_utils.h"

// releases both dongles and starts their cooldown; mirrors dongles_grant
void	dongles_release(t_simulation *sim, t_coder *coder)
{
	int		left;
	int		right;
	long	now;
	int		first;
	int		second;

	left = coder->id - 1;
	right = coder->id % sim->config.coders;
	if (left == right) // N == 1: nothing was ever really held
		return ;
	if (left < right)
	{
    	first = left;
    	second = right;	
	}
	else
	{
    	first = right;
    	second = left;
	}
	now = time_now_ms(); // captured once, so both dongles cool down in sync
	pthread_mutex_lock(&sim->dongles[first].mutex);  // protects dongle[left]
	pthread_mutex_lock(&sim->dongles[second].mutex); // protects dongle[right]
	sim->dongles[left].owner_id = 0;   // unowned again
	sim->dongles[right].owner_id = 0;
	sim->dongles[left].available_at = now + sim->config.cooldown; // start cooldown
	sim->dongles[right].available_at = now + sim->config.cooldown;
	pthread_mutex_unlock(&sim->dongles[second].mutex);
	pthread_mutex_unlock(&sim->dongles[first].mutex);
}
