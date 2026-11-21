/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_alloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main_runtime.h"

int	allocate_runtime(t_runtime *r, int n)
{
	r->count = n;
	r->data = malloc(sizeof(t_data) * (size_t)n);
	r->dongles = malloc(sizeof(t_dongle) * (size_t)n);
	r->queues = malloc(sizeof(t_queue) * (size_t)n);
	r->threads = malloc(sizeof(pthread_t) * (size_t)n);
	r->locks = malloc(sizeof(pthread_mutex_t) * (size_t)n);
	r->states = malloc(sizeof(pthread_cond_t) * (size_t)n);
	if (!r->data || !r->dongles || !r->queues
		|| !r->threads || !r->locks || !r->states)
		return (1);
	memset(r->queues, 0, sizeof(t_queue) * (size_t)n);
	return (0);
}

int	init_shared(t_runtime *r)
{
	int			i;

	i = 0;
	while (i < 4)
	{
		if (pthread_mutex_init(&r->shared[i], NULL))
			return (1);
		r->shared_ready++;
		i++;
	}
	return (0);
}

int	init_dongles(t_runtime *r)
{
	int			i;

	i = 0;
	while (i < r->count)
	{
		if (pthread_mutex_init(&r->locks[i], NULL))
			return (1);
		if (pthread_cond_init(&r->states[i], NULL))
		{
			pthread_mutex_destroy(&r->locks[i]);
			return (1);
		}
		r->dongles_ready++;
		r->queues[i].queue = malloc(sizeof(t_request) * (size_t)r->count);
		if (!r->queues[i].queue)
			return (1);
		i++;
	}
	return (0);
}
