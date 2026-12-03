/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:09:01 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/03 14:42:10 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

long long	calc_deadline(t_entry *entry)
{
	return (entry->coder->last_compile_start + entry->coder->time_to_burnout);
}

int	compare_arrival(t_entry *entry1, t_entry *entry2)
{
	if (entry1->arrival_n < entry2->arrival_n)
		return (-1);
	else
		return (1);
}

int	get_child(int i, int first)
{
	if (first == 1)
		return (2 * i + 1);
	else
		return (2 * i + 2);
}

int	get_smaller_child(t_heap *heap, int child1, int child2)
{
	if (compare(&heap->items[child1], &heap->items[child2], heap) > 0)
		return (child2);
	else
		return (child1);
}

t_entry	extract_top(t_heap *heap)
{
	t_entry	top_entry;

	top_entry = heap->items[0];
	heap->items[0] = heap->items[heap->size - 1];
	heap->size -= 1;
	return (top_entry);
}
