/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:46:01 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:05 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	is_burnout(t_coder *coder)
{
	if (coder->last_compile_start + coder->time_to_burnout < get_time())
		return (1);
	else
		return (0);
}

int	is_compiled(t_shared_state *state)
{
	int	i;
	int	compile_count;
	int	n_of_compiles_req;

	n_of_compiles_req = state->number_of_compiles_required;
	compile_count = 0;
	i = 0;
	while (i < state->n_coders)
	{
		if (state->coders[i].compile_count >= n_of_compiles_req)
			compile_count++;
		i++;
	}
	if (compile_count == state->n_coders)
		return (1);
	return (0);
}

int	is_compiled_or_burnout(t_shared_state *state)
{
	int	i;
	int	burnout;
	int	compiled;

	i = 0;
	compiled = 0;
	burnout = 0;
	if (is_compiled(state))
		compiled = 1;
	while (i < state->n_coders)
	{
		if (is_burnout(&state->coders[i]))
			burnout = 1;
		i++;
	}
	if (burnout == 1 || compiled == 1)
		return (1);
	else
		return (0);
}

void	sim_stop(t_shared_state *state)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&state->state_mutex);
	state->sim_running = 0;
	pthread_mutex_unlock(&state->state_mutex);
	while (i < state->n_coders)
	{
		pthread_mutex_lock(&state->dongles[i].mutex);
		state->dongles[i].is_sim_stop = 1;
		pthread_cond_broadcast(&state->dongles[i].coders_waiting);
		pthread_mutex_unlock(&state->dongles[i].mutex);
		i++;
	}
}

void	*run_sim(void *arg)
{
	t_shared_state	*state;
	int				id;

	id = 0;
	state = (t_shared_state *)arg;
	while (state->sim_running == 1)
	{
		pthread_mutex_lock(&state->state_mutex);
		if (is_compiled_or_burnout(state))
		{
			id = get_id(state);
			pthread_mutex_unlock(&state->state_mutex);
			sim_stop(state);
			if (id > 0)
				print_log(state, id, "burned out");
			break ;
		}
		pthread_mutex_unlock(&state->state_mutex);
		usleep(ONE_MS);
	}
	return (NULL);
}
