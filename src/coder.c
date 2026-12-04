/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:57:37 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/04 17:21:57 by nda-roch         ###   ########.fr       */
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

void	compile(void)
{
}

void	debug_and_refactor(void)
{
}

int	is_running(t_shared_state *state)
{
	int	running;

	pthread_mutex_lock(&state->state_mutex);
	running = state->sim_running;
	pthread_mutex_unlock(&state->state_mutex);
	return (running);
}

void	thread(void)
{
}
