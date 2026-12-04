/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:54:07 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/04 10:02:59 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	init_mutexes(t_shared_state *state)
{
	int	i;

	i = 0;
	if (pthread_mutex_init(&state->log_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&state->state_mutex, NULL) != 0)
		return (1);
	while (i < state->n_coders)
	{
		if (pthread_mutex_init(&state->dongles[i].mutex, NULL) != 0)
			return (1);
		if (pthread_cond_init(&state->dongles[i].coders_waiting, NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

int	init_dongles(t_shared_state *state)
{
	int	i;

	i = 0;
	state->dongles = malloc(sizeof(t_dongle) * state->n_coders);
	if (state->dongles == NULL)
		return (1);
	while (i < state->n_coders)
	{
		state->dongles[i].id = i + 1;
		state->dongles[i].is_held = 0;
		state->dongles[i].time_to_free = 0;
		i++;
	}
	return (0);
}

int	init_coders(t_shared_state *state, t_args *args)
{
	int	i;

	i = 0;
	state->coders = malloc(sizeof(t_coder) * state->n_coders);
	if (state->coders == NULL)
		return (1);
	state->start_time = get_time();
	while (i < state->n_coders)
	{
		state->coders[i].id = i + 1;
		state->coders[i].compile_count = 0;
		state->coders[i].last_compile_start = state->start_time;
		state->coders[i].time_to_burnout = args->time_to_burnout;
		i++;
	}
	return (0);
}
