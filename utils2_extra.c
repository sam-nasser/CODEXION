/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2_extra.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	monitor(t_data *data)
{
	int			i;

	while (!get_stop(data))
	{
		i = 0;
		while (i < data->number_of_coders)
		{
			if (check_burnout(&data[i]))
			{
				stop_all_dongles(data);
				return ;
			}
			i++;
		}
		compiles_required(data);
		usleep(1000);
	}
}
