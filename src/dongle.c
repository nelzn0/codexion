/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 11:31:31 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:02 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	take_dongle(t_dongle *dongle, t_coder *coder)
{
	t_entry	entry;

	pthread_mutex_lock(&dongle->mutex);
	entry.arrival_n = dongle->arrival_count;
	entry.coder = coder;
	dongle->arrival_count += 1;
	push(&dongle->heap, &entry);
	while (!dongle_ready(dongle, coder) && !dongle->is_sim_stop)
	{
		wait_for_dongle(dongle, coder);
	}
	if (dongle->is_sim_stop)
	{
		pop(&dongle->heap);
		pthread_mutex_unlock(&dongle->mutex);
		return (1);
	}
	dongle->is_held = 1;
	pop(&dongle->heap);
	pthread_mutex_unlock(&dongle->mutex);
	return (0);
}

void	release_dongle(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_held = 0;
	dongle->time_to_free = get_time() + dongle->dongle_cooldown;
	pthread_cond_broadcast(&dongle->coders_waiting);
	pthread_mutex_unlock(&dongle->mutex);
}

int	dongle_ready(t_dongle *dongle, t_coder *coder)
{
	return (!dongle->is_held && get_time() >= dongle->time_to_free
		&& is_next_in_heap(dongle, coder));
}

int	is_next_in_heap(t_dongle *dongle, t_coder *coder)
{
	if (dongle->heap.size == 0)
		return (0);
	return (dongle->heap.items[0].coder == coder);
}

void	wait_for_dongle(t_dongle *dongle, t_coder *coder)
{
	struct timespec	deadline;

	deadline.tv_sec = dongle->time_to_free / MS_PER_SEC;
	deadline.tv_nsec = (dongle->time_to_free % MS_PER_SEC) * NS_PER_MS;
	if (dongle->is_held == 1)
	{
		pthread_cond_wait(&dongle->coders_waiting, &dongle->mutex);
	}
	else
	{
		if (get_time() < dongle->time_to_free && is_next_in_heap(dongle, coder))
		{
			pthread_cond_timedwait(&dongle->coders_waiting, &dongle->mutex,
				&deadline);
		}
		else
			pthread_cond_wait(&dongle->coders_waiting, &dongle->mutex);
	}
}
