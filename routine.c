/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	take_dongle(t_dongle *dongle, t_data *data)
{
	int			stopped;

	pthread_mutex_lock(dongle->lock);
	if (dongle->stopping || get_stop(data))
	{
		pthread_mutex_unlock(dongle->lock);
		return (1);
	}
	enqueue(dongle->queue, data->id, get_deadline(data), data->scheduler);
	pthread_cond_broadcast(dongle->state);
	stopped = finish_dongle_wait(dongle, data);
	pthread_mutex_unlock(dongle->lock);
	return (stopped);
}

int	release_dongle(t_dongle *dongle, t_data *data)
{
	pthread_mutex_lock(dongle->lock);
	dongle->cooldown_until = get_time_in_ms()
		+ data->dongle_cooldown;
	dongle->available = 1;
	pthread_cond_broadcast(dongle->state);
	pthread_mutex_unlock(dongle->lock);
	return (0);
}

int	finish_dongle_wait(t_dongle *dongle, t_data *data)
{
	int			stopped;

	stopped = wait_for_dongle(dongle, data);
	if (stopped)
		remove_from_queue(dongle->queue, data->id, data->scheduler);
	else
	{
		dequeue(dongle->queue, data->scheduler);
		dongle->available = 0;
	}
	pthread_cond_broadcast(dongle->state);
	return (stopped);
}

int	take_left_first(t_data *data)
{
	if (take_dongle(data->left_dongle, data))
		return (1);
	log_state(data, "has taken a dongle\n");
	if (take_dongle(data->right_dongle, data))
	{
		release_dongle(data->left_dongle, data);
		return (1);
	}
	log_state(data, "has taken a dongle\n");
	return (0);
}

int	take_right_first(t_data *data)
{
	if (take_dongle(data->right_dongle, data))
		return (1);
	log_state(data, "has taken a dongle\n");
	if (take_dongle(data->left_dongle, data))
	{
		release_dongle(data->right_dongle, data);
		return (1);
	}
	log_state(data, "has taken a dongle\n");
	return (0);
}
