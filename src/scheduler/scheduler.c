#include "scheduler.h"
#include "queue.h"
#include "time_utils.h"

// true if coder `a` should be served before coder `b`
int	scheduler_higher(t_simulation *sim, t_coder *a, t_coder *b)
{
	// EDF mode: whoever is CLOSER to burning out goes first
	if (sim->config.scheduler == CODEXION_SCHED_EDF
		&& a->last_compile_start + sim->config.burnout
		!= b->last_compile_start + sim->config.burnout) // only if not tied
		return (a->last_compile_start + sim->config.burnout
			< b->last_compile_start + sim->config.burnout);
	// FIFO primary rule (and EDF's tie-breaker): earliest arrival first
	if (a->arrival != b->arrival)
		return (a->arrival < b->arrival);
	// arrival tied (same millisecond): fall back to insertion order
	if (a->sequence != b->sequence)
		return (a->sequence < b->sequence);
	// should be unreachable (sequence is always unique), final fallback
	return (a->id < b->id);
}

// stamps arrival time + sequence number, then inserts into the heap
int	scheduler_insert(t_simulation *sim, t_coder *coder)
{
	coder->arrival = time_now_ms();       // when THIS request started waiting
	coder->sequence = sim->next_sequence++; // unique ticket number, for tie-breaks
	return (queue_push(sim, coder));
}

// linear scan over every queued coder; returns the heap-array INDEX of
// the best-priority coder that is CURRENTLY eligible, or -1 if none is
int	scheduler_best_eligible(t_simulation *sim, long now)
{
	int		best;
	int		i;
	t_coder	*coder;

	best = -1; // no eligible candidate found yet
	i = 0;
	while (i < sim->heap.size)
	{
		coder = sim->heap.items[i];
		// eligible only if: not the N==1 degenerate case, both dongles
		// unowned, and both dongles off cooldown right now
		if ((coder->id - 1) != ((coder->id % sim->config.coders))
			&& sim->dongles[coder->id - 1].owner_id == 0
			&& sim->dongles[coder->id % sim->config.coders].owner_id == 0
			&& sim->dongles[coder->id - 1].available_at <= now
			&& sim->dongles[coder->id % sim->config.coders].available_at <= now
			// among eligible candidates, keep only the highest priority one
			&& (best < 0 || scheduler_higher(sim, coder,
				sim->heap.items[best])))
			best = i;
		i++;
	}
	return (best);
}
