/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:58:30 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:03 by nda-roch         ###   ########.fr       */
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

void	push(t_heap *heap, t_entry *entry)
{
	int	i;

	if (heap->size < heap->capacity)
	{
		heap->items[heap->size] = *entry;
		heap->size += 1;
		i = heap->size - 1;
		while (i > 0 && compare(&heap->items[i], &heap->items[(i - 1) / 2],
				heap) < 0)
		{
			swap(heap, i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
	}
}

t_entry	pop(t_heap *heap)
{
	t_entry	top_entry;
	int		i;
	int		candidate;

	top_entry = extract_top(heap);
	i = 0;
	while (get_child(i, 1) < heap->size || get_child(i, 2) < heap->size)
	{
		if (get_child(i, 2) < heap->size)
			candidate = get_smaller_child(heap, get_child(i, 1), get_child(i,
						2));
		else
			candidate = get_child(i, 1);
		if (compare(&heap->items[i], &heap->items[candidate], heap) > 0)
		{
			swap(heap, i, candidate);
			i = candidate;
		}
		else
			break ;
	}
	return (top_entry);
}
