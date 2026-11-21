/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_deadline(t_data *data)
{
	long			deadline;

	pthread_mutex_lock(data->state_mutex);
	deadline = data->last_compile_start
		+ data->time_to_burnout;
	pthread_mutex_unlock(data->state_mutex);
	return (deadline);
}

int	must_wait(t_dongle *dongle, t_data *data)
{
	if (dongle->available == 0)
		return (1);
	if (dongle->queue->queue[0].id != data->id)
		return (1);
	if (get_time_in_ms() < dongle->cooldown_until)
		return (1);
	return (0);
}

void	ms_to_timespec(long ms, struct timespec *ts)
{
	ts->tv_sec = ms / 1000;
	ts->tv_nsec = (ms % 1000) * 1000000L;
}

int	wait_for_dongle(t_dongle *dongle, t_data *data)
{
	struct timespec	ts;

	while (!dongle->stopping && !get_stop(data)
		&& must_wait(dongle, data))
	{
		if (dongle->available
			&& get_time_in_ms() < dongle->cooldown_until)
		{
			ms_to_timespec(dongle->cooldown_until, &ts);
			pthread_cond_timedwait(dongle->state, dongle->lock, &ts);
		}
		else
			pthread_cond_wait(dongle->state, dongle->lock);
	}
	return (dongle->stopping || get_stop(data));
}

long	get_time_in_ms(void)
{
	struct timeval	tv;
	long			seconds;
	long			milliseconds;
	long			microseconds;

	if (gettimeofday(&tv, NULL) != 0)
		return (1);
	seconds = tv.tv_sec;
	microseconds = tv.tv_usec;
	milliseconds = seconds * 1000 + microseconds / 1000;
	return (milliseconds);
}
