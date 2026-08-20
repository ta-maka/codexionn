#include "dongle.h"

// atomically grants a coder BOTH neighbouring dongles, or neither.
// only ever called with state_lock already held (from manager_dispatch)
int	dongles_grant(t_simulation *sim, t_coder *coder, long now)
{
	int	left;
	int	right;
	int	lo;
	int	hi;

	left = coder->id - 1;                    // left dongle index (0..N-1)
	right = coder->id % sim->config.coders;  // right dongle index, wraps at N
	if (left == right) // N == 1: no second distinct dongle to pair with
		return (1);
	// always lock the LOWER index first, regardless of left/right, so
	// lock order is globally consistent (ascending) for every coder,
	// including the wraparound one (id == N) -- prevents the circular
	// lock-order-inversion a raw left/right order would create
	lo = left < right ? left : right;
	hi = left < right ? right : left;
	pthread_mutex_lock(&sim->dongles[lo].mutex);
	pthread_mutex_lock(&sim->dongles[hi].mutex);
	// both must be unowned AND off cooldown to grant
	if (sim->dongles[left].owner_id || sim->dongles[right].owner_id
		|| sim->dongles[left].available_at > now
		|| sim->dongles[right].available_at > now)
	{
		pthread_mutex_unlock(&sim->dongles[hi].mutex);
		pthread_mutex_unlock(&sim->dongles[lo].mutex);
		return (1); // not eligible right now
	}
	sim->dongles[left].owner_id = coder->id;  // flip ownership, both at once
	sim->dongles[right].owner_id = coder->id;
	pthread_mutex_unlock(&sim->dongles[hi].mutex);
	pthread_mutex_unlock(&sim->dongles[lo].mutex);
	return (0);
}
