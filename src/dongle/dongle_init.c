#include "dongle.h"

int	dongles_init(t_simulation *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(*sim->dongles) * sim->config.coders);
	if (!sim->dongles)
		return (1);
	i = 0;
	while (i < sim->config.coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].available_at = sim->start_time; // usable from t=0
		sim->dongles[i].owner_id = 0;                   // 0 = unowned
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
			return (1); // dongles_ready already reflects how many succeeded
		sim->dongles_ready++; // bumped right after THIS mutex succeeds
		i++;
	}
	return (0);
}
