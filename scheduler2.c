/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	sift_up(t_request *heap, int i, int scheduler)
{
	int			parent;
	t_request	temp;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!higher_priority(heap[i], heap[parent], scheduler))
			break ;
		temp = heap[parent];
		heap[parent] = heap[i];
		heap[i] = temp;
		i = parent;
	}
}

int	smallest_child(t_request *heap, int count, int i, int scheduler)
{
	int			left;
	int			right;
	int			smallest;

	left = 2 * i + 1;
	right = 2 * i + 2;
	smallest = i;
	if (left < count
		&& higher_priority(heap[left], heap[smallest], scheduler))
		smallest = left;
	if (right < count
		&& higher_priority(heap[right], heap[smallest], scheduler))
		smallest = right;
	return (smallest);
}

void	sift_down(t_request *heap, int count, int i, int scheduler)
{
	int			smallest;
	t_request	temp;

	while (1)
	{
		smallest = smallest_child(heap, count, i, scheduler);
		if (smallest == i)
			break ;
		temp = heap[i];
		heap[i] = heap[smallest];
		heap[smallest] = temp;
		i = smallest;
	}
}

int	higher_priority(t_request a, t_request b, int scheduler)
{
	if (scheduler == FIFO)
		return (a.sequence < b.sequence);
	if (a.priority != b.priority)
		return (a.priority < b.priority);
	return (a.sequence < b.sequence);
}
