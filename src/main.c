/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:31:44 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 14:44:21 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

int	main(int argc, char **argv)
{
	int				is_parsed;
	int				i;
	t_args			args;
	t_shared_state	state;
	pthread_t		*thread;
	pthread_t		monitor;

	i = 0;
	is_parsed = parser(argc, argv, &args);
	state.n_coders = args.number_of_coders;
	if (is_parsed)
	{
		return (1);
	}
	else
	{
		if (init_dongles(&state, &args) != 0)
			return (1);
		if (init_mutexes(&state) != 0)
			return (1);
		if (init_coders(&state, &args) != 0)
			return (1);
		thread = malloc(sizeof(pthread_t) * state.n_coders);
		if (thread == NULL)
			return (1);
		state.number_of_compiles_required = args.number_of_compiles_required;
		state.sim_running = 1;
		pthread_create(&monitor, NULL, run_sim, &state);
		while (i < (args.number_of_coders))
		{
			pthread_create(&thread[i], NULL, start_thread, &state.coders[i]);
			i++;
		}
		i = 0;
		while (i < (args.number_of_coders))
		{
			pthread_join(thread[i], NULL);
			i++;
		}
		pthread_join(monitor, NULL);
		free(thread);
		free_all(&state);
		return (0);
	}
}
