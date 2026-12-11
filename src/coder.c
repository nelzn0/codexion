/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:57:37 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:01 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	take(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = get_first_dongle(coder);
	if (first == coder->left_d)
		second = coder->right_d;
	else
		second = coder->left_d;
	if (take_and_log(coder, first))
		return (1);
	if (take_and_log(coder, second))
	{
		release_dongle(first);
		return (1);
	}
	return (0);
}

void	compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->state->state_mutex);
	if (coder->state->sim_running == 1)
	{
		coder->last_compile_start = get_time();
		coder->compile_count += 1;
		print_log(coder->state, coder->id, "is compiling");
		pthread_mutex_unlock(&coder->state->state_mutex);
		usleep(coder->time_to_compile * US_PER_MS);
	}
	else
	{
		pthread_mutex_unlock(&coder->state->state_mutex);
		return ;
	}
	release_dongle(coder->left_d);
	release_dongle(coder->right_d);
}

void	debug_and_refactor(t_coder *coder)
{
	pthread_mutex_lock(&coder->state->state_mutex);
	if (coder->state->sim_running == 1)
	{
		print_log(coder->state, coder->id, "is debugging");
		pthread_mutex_unlock(&coder->state->state_mutex);
		usleep(coder->time_to_debug * US_PER_MS);
	}
	else
	{
		pthread_mutex_unlock(&coder->state->state_mutex);
		return ;
	}
	pthread_mutex_lock(&coder->state->state_mutex);
	if (coder->state->sim_running == 1)
	{
		print_log(coder->state, coder->id, "is refactoring");
		pthread_mutex_unlock(&coder->state->state_mutex);
		usleep(coder->time_to_refactor * US_PER_MS);
	}
	else
	{
		pthread_mutex_unlock(&coder->state->state_mutex);
		return ;
	}
}

int	is_running(t_shared_state *state)
{
	int	running;

	pthread_mutex_lock(&state->state_mutex);
	running = state->sim_running;
	pthread_mutex_unlock(&state->state_mutex);
	return (running);
}

void	*start_thread(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (is_running(coder->state))
	{
		if (take(coder) != 0)
			return (NULL);
		compile(coder);
		debug_and_refactor(coder);
	}
	return (NULL);
}
