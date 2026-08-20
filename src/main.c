#include "simulation.h"

int	main(int argc, char **argv)
{
	t_simulation	sim;

	// step 1: parse argv + allocate/init mutexes, coders, dongles, heap
	if (simulation_init(&sim, argc, argv) != 0)
		return (1); // init itself already cleaned up on failure
	// step 2: spawn all threads, block until the whole simulation ends
	if (simulation_start(&sim) != 0)
	{
		simulation_destroy(&sim); // start failed partway -> still cleanup
		return (1);
	}
	// step 3: destroy every resource created during init (always runs)
	simulation_destroy(&sim);
	return (0);
}
