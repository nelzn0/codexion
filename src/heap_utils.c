/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:09:01 by nda-roch          #+#    #+#             */
/*   Updated: 2026/11/27 13:16:54 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

long long	calc_deadline(t_entry *entry)
{
	return (entry->coder->last_compile_start
		+ entry->coder->time_to_burnout);
}

int	compare_arrival(t_entry *entry1, t_entry *entry2)
{
	if (entry1->arrival_n < entry2->arrival_n)
		return (-1);
	else
		return (1);
}
