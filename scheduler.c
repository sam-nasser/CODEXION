/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	enqueue(t_queue *queue, int id, long deadline, int scheduler)
{
	int			i;

	i = queue->count;
	queue->queue[i].id = id;
	queue->queue[i].priority = deadline;
	queue->queue[i].sequence = queue->next_sequence++;
	queue->count++;
	sift_up(queue->queue, i, scheduler);
}

void	dequeue(t_queue *queue, int scheduler)
{
	if (queue->count == 0)
		return ;
	queue->count--;
	if (queue->count > 0)
	{
		queue->queue[0] = queue->queue[queue->count];
		sift_down(queue->queue, queue->count, 0, scheduler);
	}
}

void	repair_heap(t_queue *queue, int i, int scheduler)
{
	int			parent;

	if (i > 0)
	{
		parent = (i - 1) / 2;
		if (higher_priority(queue->queue[i],
				queue->queue[parent], scheduler))
		{
			sift_up(queue->queue, i, scheduler);
			return ;
		}
	}
	sift_down(queue->queue, queue->count, i, scheduler);
}

void	remove_from_queue(t_queue *queue, int coder_id, int scheduler)
{
	int			i;

	i = 0;
	while (i < queue->count && queue->queue[i].id != coder_id)
		i++;
	if (i == queue->count)
		return ;
	queue->count--;
	if (i == queue->count)
		return ;
	queue->queue[i] = queue->queue[queue->count];
	repair_heap(queue, i, scheduler);
}
