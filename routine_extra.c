/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_extra.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	coder_routine(t_data *data)
{
	if (data->number_of_coders == 1)
		return (single_coder(data));
	if (data->id % 2)
		return (take_left_first(data));
	return (take_right_first(data));
}

void	compile_code(t_data *data)
{
	set_last_compile(data);
	log_state(data, "is compiling\n");
	usleep(data->time_to_compile * 1000);
	pthread_mutex_lock(data->compile);
	data->compile_count++;
	pthread_mutex_unlock(data->compile);
	release_dongle(data->left_dongle, data);
	release_dongle(data->right_dongle, data);
}

void	*compiling(void *arg)
{
	t_data		*data;

	data = arg;
	while (get_stop(data) != 1 && coder_routine(data) == 0)
	{
		compile_code(data);
		log_state(data, "is debugging\n");
		interruptible_sleep(data, data->time_to_debug);
		log_state(data, "is refactoring\n");
		interruptible_sleep(data, data->time_to_refactor);
	}
	return (NULL);
}

int	single_coder(t_data *data)
{
	if (take_dongle(data->left_dongle, data))
		return (1);
	log_state(data, "has taken a dongle\n");
	while (!get_stop(data))
		usleep(1000);
	release_dongle(data->left_dongle, data);
	return (1);
}
