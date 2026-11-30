/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:58:30 by nda-roch          #+#    #+#             */
/*   Updated: 2026/11/27 14:09:21 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	heap_init(t_heap *heap, int capacity, t_scheduler scheduler)
{
	heap->capacity = capacity;
	heap->items = malloc(sizeof(t_entry) * capacity);
	if (!heap->items)
		return (1);
	heap->size = 0;
	heap->scheduler_type = scheduler;
	return (0);
}

int	compare(t_entry *entry1, t_entry *entry2, t_heap *heap)
{
	if (heap->scheduler_type == FIFO)
		return (compare_arrival(entry1, entry2));
	else
	{
		if (calc_deadline(entry1) < calc_deadline(entry2))
			return (-1);
		else if (calc_deadline(entry1) == calc_deadline(entry2))
			return (compare_arrival(entry1, entry2));
		else
			return (1);
	}
}

void	swap(t_heap *heap, int pos1, int pos2)
{
	t_entry	temp;

	temp = heap->items[pos1];
	heap->items[pos1] = heap->items[pos2];
	heap->items[pos2] = temp;
}

compare(&heap->items[child1], &heap->items[child2], heap)

void	push(t_heap *heap, t_entry *entry)
{
	int	i;

	if (heap->size < heap->capacity)
	{
		heap->items[heap->size] = *entry;
		heap->size += 1;
		i = heap->size - 1;
		while (i > 0
			&& compare(&heap->items[i], &heap->items[(i - 1) / 2], heap) < 0)
		{
			swap(heap, i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
	}
}

t_entry	pop(t_heap *heap)
{
	t_entry	top_entry;
	int i;
	int child1;
	int child2;

	i = 0;
	child1 = 2 * i + 1;
	child2 = 2 * i + 2;

	top_entry = heap->items[0];
	heap->items[0] = heap->items[heap->size - 1];
	heap->size -= 1;

	return (top_entry);
}
