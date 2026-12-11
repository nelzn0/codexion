/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:12:05 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:06 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

long long	long_atoi(const char *str)
{
	long long	n;
	long long	sym;

	n = 0;
	sym = 1;
	while ((*str >= 9 && *str <= 13) || (*str == ' '))
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
		{
			sym = -1;
		}
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		n = n * 10 + (*str - '0');
		str++;
	}
	return (n * sym);
}

void	free_heap(t_heap *heap)
{
	free(heap->items);
	heap->items = NULL;
}

long long	get_time(void)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return ((now.tv_sec * MS_PER_SEC) + (now.tv_nsec / NS_PER_MS));
}

void	free_all(t_shared_state *state)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&state->log_mutex);
	pthread_mutex_destroy(&state->state_mutex);
	while (i < (state->n_coders))
	{
		pthread_mutex_destroy(&state->dongles[i].mutex);
		pthread_cond_destroy(&state->dongles[i].coders_waiting);
		free_heap(&state->dongles[i].heap);
		i++;
	}
	free(state->dongles);
	free(state->coders);
}

t_dongle	*get_first_dongle(t_coder *coder)
{
	t_dongle	*first;

	if (coder->id % 2 == 0)
		first = coder->left_d;
	else
		first = coder->right_d;
	return (first);
}
