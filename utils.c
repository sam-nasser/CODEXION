/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_data *data, char *message)
{
	long		now;
	long		t;

	pthread_mutex_lock(data->log_mutex);
	if (get_stop(data) == 1)
	{
		pthread_mutex_unlock(data->log_mutex);
		return ;
	}
	now = get_time_in_ms();
	t = now - data->simulation_time;
	printf("%ld %d %s", t, data->id, message);
	pthread_mutex_unlock(data->log_mutex);
}

int	get_stop(t_data *data)
{
	int			stop;

	pthread_mutex_lock(data->stop_mutex);
	stop = *(data->stop_simulation);
	pthread_mutex_unlock(data->stop_mutex);
	return (stop);
}

void	set_stop(t_data *data, int value)
{
	pthread_mutex_lock(data->stop_mutex);
	*(data->stop_simulation) = value;
	pthread_mutex_unlock(data->stop_mutex);
}

void	set_last_compile(t_data *data)
{
	pthread_mutex_lock(data->state_mutex);
	data->last_compile_start = get_time_in_ms();
	pthread_mutex_unlock(data->state_mutex);
}

int	check_burnout(t_data *data)
{
	long		last;
	long		now;

	pthread_mutex_lock(data->state_mutex);
	last = data->last_compile_start;
	pthread_mutex_unlock(data->state_mutex);
	now = get_time_in_ms();
	if (now - last <= data->time_to_burnout)
		return (0);
	pthread_mutex_lock(data->log_mutex);
	if (!get_stop(data))
	{
		set_stop(data, 1);
		printf("%ld %d burned out\n", now - data->simulation_time, data->id);
	}
	pthread_mutex_unlock(data->log_mutex);
	return (1);
}
