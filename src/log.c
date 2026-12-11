/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 12:17:31 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:46:17 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

void	print_log(t_shared_state *state, int id, char *msg)
{
	long long	timestamp;

	pthread_mutex_lock(&state->log_mutex);
	timestamp = get_time() - state->start_time;
	printf("%lld %d %s\n", timestamp, id, msg);
	pthread_mutex_unlock(&state->log_mutex);
}

int	get_id(t_shared_state *state)
{
	int			i;
	int			id;
	long long	deadline;
	long long	earliest;

	i = 0;
	id = 0;
	earliest = 0;
	while (i < state->n_coders)
	{
		deadline = state->coders[i].last_compile_start
			+ state->coders[i].time_to_burnout;
		if (is_burnout(&state->coders[i]) && (id == 0 || deadline < earliest))
		{
			id = state->coders[i].id;
			earliest = deadline;
		}
		i++;
	}
	return (id);
}
