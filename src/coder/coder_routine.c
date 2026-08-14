#include "coder.h"

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!coder->sim->stop)
	{
		if (coder->state == CODER_FINISHED
			|| coder->state == CODER_BURNED_OUT)
			break ;
		if (coder_request(coder) != 0)
			break ;
		if (coder_wait(coder) != 0)
			break ;
		if (coder_compile(coder) != 0)
			break ;
		if (coder_debug(coder) != 0)
			break ;
		if (coder_refactor(coder) != 0)
			break ;
		coder_finish_cycle(coder);
	}
	return (NULL);
}
