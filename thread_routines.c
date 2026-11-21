/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routines.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*monitor_routine(void *arg)
{
	t_data		*data;

	data = arg;
	monitor(data);
	return (NULL);
}

void	wake_all_coders(t_data *data)
{
	int			i;

	i = 0;
	while (i < data[0].number_of_coders)
	{
		pthread_mutex_lock(data[i].left_dongle->lock);
		pthread_cond_broadcast(data[i].left_dongle->state);
		pthread_mutex_unlock(data[i].left_dongle->lock);
		i++;
	}
}

void	stop_all_dongles(t_data *data)
{
	int			i;
	t_dongle	*dongle;

	i = 0;
	while (i < data[0].number_of_coders)
	{
		dongle = data[i].left_dongle;
		pthread_mutex_lock(dongle->lock);
		dongle->stopping = 1;
		pthread_cond_broadcast(dongle->state);
		pthread_mutex_unlock(dongle->lock);
		i++;
	}
}

void	compiles_required(t_data *data)
{
	int			i;
	int			completed;

	i = 0;
	completed = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_lock(data->compile);
		if (data[i].compile_count >= data->number_of_compiles_required)
			completed++;
		pthread_mutex_unlock(data->compile);
		i++;
	}
	if (completed == data->number_of_coders)
	{
		set_stop(data, 1);
		stop_all_dongles(data);
	}
}
