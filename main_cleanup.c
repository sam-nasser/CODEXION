/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_cleanup.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main_runtime.h"

void	cleanup_runtime(t_runtime *r)
{
	int			i;

	i = 0;
	while (i < r->dongles_ready)
	{
		free(r->queues[i].queue);
		pthread_cond_destroy(&r->states[i]);
		pthread_mutex_destroy(&r->locks[i]);
		i++;
	}
	i = 0;
	while (i < r->shared_ready)
		pthread_mutex_destroy(&r->shared[i++]);
	free(r->data);
	free(r->dongles);
	free(r->queues);
	free(r->threads);
	free(r->locks);
	free(r->states);
}
