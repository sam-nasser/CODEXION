/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_run.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main_runtime.h"

void	join_workers(t_runtime *r)
{
	int			i;

	i = 0;
	while (i < r->threads_started)
	{
		pthread_join(r->threads[i], NULL);
		i++;
	}
}

int	run_runtime(t_runtime *r)
{
	int			i;

	i = 0;
	while (i < r->count)
	{
		if (pthread_create(&r->threads[i], NULL, compiling, &r->data[i]))
			break ;
		r->threads_started++;
		i++;
	}
	if (i == r->count && !pthread_create(&r->monitor,
			NULL, monitor_routine, r->data))
	{
		pthread_join(r->monitor, NULL);
		join_workers(r);
		return (0);
	}
	set_stop(r->data, 1);
	stop_all_dongles(r->data);
	join_workers(r);
	return (1);
}
