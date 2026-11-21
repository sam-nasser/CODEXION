/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main_runtime.h"

void	init_one_coder(t_runtime *r, t_data *cfg, int i, long start)
{
	t_data		*d;

	d = &r->data[i];
	*d = *cfg;
	d->id = i + 1;
	d->simulation_time = start;
	d->last_compile_start = start;
	d->compile_count = 0;
	d->stop_simulation = &r->stop;
	d->log_mutex = &r->shared[0];
	d->stop_mutex = &r->shared[1];
	d->state_mutex = &r->shared[2];
	d->compile = &r->shared[3];
	d->left_dongle = &r->dongles[i];
	d->right_dongle = &r->dongles[(i + 1) % r->count];
}

void	init_one_dongle(t_runtime *r, int i)
{
	r->dongles[i].lock = &r->locks[i];
	r->dongles[i].state = &r->states[i];
	r->dongles[i].queue = &r->queues[i];
	r->dongles[i].available = 1;
	r->dongles[i].stopping = 0;
	r->dongles[i].cooldown_until = 0;
	r->queues[i].count = 0;
	r->queues[i].next_sequence = 0;
}

int	init_runtime(t_runtime *r, t_data *config)
{
	long		start;
	int			i;

	if (init_shared(r) || init_dongles(r))
		return (1);
	start = get_time_in_ms();
	i = 0;
	while (i < r->count)
	{
		init_one_dongle(r, i);
		init_one_coder(r, config, i, start);
		i++;
	}
	return (0);
}
