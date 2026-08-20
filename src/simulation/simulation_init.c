#include "simulation.h"
#include "config.h"
#include "queue.h"
#include "dongle.h"
#include "time_utils.h"

// runs before any thread exists (called from simulation_init, before
// any pthread_create), so no lock is needed here at all
static void	init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coders)
	{
		sim->coders[i].id = i + 1;                       // ids start at 1
		sim->coders[i].state = CODER_WAITING;             // initial state
		sim->coders[i].last_compile_start = sim->start_time; // burnout clock seed
		sim->coders[i].sim = sim;                         // back-pointer for threads
		sim->coders[i].arrival = 0;
		sim->coders[i].sequence = 0;
		sim->coders[i].compile_count = 0;
		sim->coders[i].queued = 0;
		sim->coders[i].granted = 0;
		sim->coders[i].pre_enqueued = 0;
		i++;
	}
}

int	simulation_init(t_simulation *sim, int argc, char **argv)
{
	// zero everything first: every "*_ready" flag and pointer becomes
	// 0/NULL, so simulation_destroy() is safe even if we fail 1 line later
	memset(sim, 0, sizeof(*sim));
	if (parse_args(argc, argv, &sim->config))
		return (fprintf(stderr, "Error: invalid arguments\n"), 1);
	sim->start_time = time_now_ms(); // t=0 reference for log timestamps
	// each mutex/cond init sets its OWN ready flag right after success,
	// so destroy() later knows exactly what was really constructed
	if (pthread_mutex_init(&sim->state_lock, NULL)) // protects all shared sim state
		return (1);
	sim->state_ready = 1;
	if (pthread_mutex_init(&sim->print_lock, NULL)) // protects stdout ordering only
		return (simulation_destroy(sim), 1);
	sim->print_ready = 1;
	if (pthread_cond_init(&sim->state_cond, NULL)) // paired with state_lock
		return (simulation_destroy(sim), 1);
	sim->cond_ready = 1;
	// allocate coders array, then init the heap and the dongle array;
	// chained with || so the first failure stops the rest
	sim->coders = malloc(sizeof(*sim->coders) * sim->config.coders);
	if (!sim->coders || queue_init(&sim->heap, sim->config.coders)
		|| dongles_init(sim))
		return (simulation_destroy(sim), 1);
	init_coders(sim); // only safe once every allocation above succeeded
	return (0);
}
