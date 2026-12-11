/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 14:36:25 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:00 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	print_take(t_coder *coder)
{
	pthread_mutex_lock(&coder->state->state_mutex);
	if (coder->state->sim_running == 1)
	{
		print_log(coder->state, coder->id, "has taken a dongle");
		pthread_mutex_unlock(&coder->state->state_mutex);
		return (0);
	}
	else
	{
		pthread_mutex_unlock(&coder->state->state_mutex);
		return (1);
	}
}

int	take_and_log(t_coder *coder, t_dongle *dongle)
{
	if (take_dongle(dongle, coder) == 1)
		return (1);
	else
	{
		if (print_take(coder) == 1)
		{
			release_dongle(dongle);
			return (1);
		}
		else
			return (0);
	}
}
