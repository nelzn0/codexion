/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:57:37 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/09 13:55:45 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	take(t_coder *coder)
{
	int			first_dongle;
	int			second_dongle;
	t_dongle	*first;
	t_dongle	*second;

	if (coder->id % 2 == 0)
	{
		first = coder->left_d;
		second = coder->right_d;
	}
	else
	{
		first = coder->right_d;
		second = coder->left_d;
	}
	first_dongle = take_dongle(first, coder);
	if (first_dongle == 1)
		return (1);
	second_dongle = take_dongle(second, coder);
	if (second_dongle == 1)
	{
		release_dongle(first);
		return (1);
	}
	return (0);
}

void	compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->state->state_mutex);
	coder->last_compile_start = get_time();
	coder->compile_count += 1;
	pthread_mutex_unlock(&coder->state->state_mutex);
	usleep(coder->time_to_compile * 1000);
	release_dongle(coder->left_d);
	release_dongle(coder->right_d);
}

void	debug_and_refactor(t_coder *coder)
{
	usleep(coder->time_to_debug * 1000);
	usleep(coder->time_to_refactor * 1000);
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
