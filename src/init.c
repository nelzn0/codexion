/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:54:07 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 15:25:55 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	init_mutexes(t_shared_state *state)
{
	int					i;
	pthread_condattr_t	settings;

	i = 0;
	if (pthread_mutex_init(&state->log_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&state->state_mutex, NULL) != 0)
		return (1);
	while (i < state->n_coders)
	{
		if (pthread_mutex_init(&state->dongles[i].mutex, NULL) != 0)
			return (1);
		pthread_condattr_init(&settings);
		pthread_condattr_setclock(&settings, CLOCK_MONOTONIC);
		if (pthread_cond_init(&state->dongles[i].coders_waiting,
				&settings) != 0)
		{
			pthread_condattr_destroy(&settings);
			return (1);
		}
		pthread_condattr_destroy(&settings);
		i++;
	}
	return (0);
}

int	init_dongles(t_shared_state *state, t_args *args)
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
		state->dongles[i].is_sim_stop = 0;
		state->dongles[i].time_to_free = 0;
		state->dongles[i].dongle_cooldown = args->dongle_cooldown;
		state->dongles[i].arrival_count = 0;
		if (heap_init(&state->dongles[i].heap, state->n_coders,
				args->scheduler) != 0)
			return (1);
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
		state->coders[i].time_to_compile = args->time_to_compile;
		state->coders[i].time_to_debug = args->time_to_debug;
		state->coders[i].time_to_refactor = args->time_to_refactor;
		state->coders[i].left_d = &state->dongles[i];
		state->coders[i].right_d = &state->dongles[(i + 1) % state->n_coders];
		state->coders[i].state = state;
		i++;
	}
	return (0);
}

int	init_all(t_shared_state *state, t_args *args)
{
	if (init_dongles(state, args) != 0)
		return (1);
	if (init_mutexes(state) != 0)
		return (1);
	if (init_coders(state, args) != 0)
		return (1);
	return (0);
}
