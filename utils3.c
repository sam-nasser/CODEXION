#include "codexion.h"


void	interruptible_sleep(t_data *data, long duration)
{
	long	end;

	end = get_time_in_ms() + duration;
	while (!get_stop(data) && get_time_in_ms() < end)
		usleep(1000);
}