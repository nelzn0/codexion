/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:31:44 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 15:03:05 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

void	create_monitor(t_shared_state *state, t_args *args, pthread_t *monitor)
{
	state->number_of_compiles_required = args->number_of_compiles_required;
	state->sim_running = 1;
	pthread_create(monitor, NULL, run_sim, state);
}

void	create_thread(t_shared_state *state, pthread_t *thread)
{
	int	i;

	i = 0;
	while (i < (state->n_coders))
	{
		pthread_create(&thread[i], NULL, start_thread, &state->coders[i]);
		i++;
	}
}

void	join_thread(t_shared_state *state, pthread_t *thread)
{
	int	i;

	i = 0;
	while (i < (state->n_coders))
	{
		pthread_join(thread[i], NULL);
		i++;
	}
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

int	main(int argc, char **argv)
{
	t_args			args;
	t_shared_state	state;
	pthread_t		*thread;
	pthread_t		monitor;

	if (parser(argc, argv, &args) == 1)
	{
		return (1);
	}
	else
	{
		state.n_coders = args.number_of_coders;
		if (init_all(&state, &args) == 1)
			return (1);
		thread = malloc(sizeof(pthread_t) * state.n_coders);
		if (thread == NULL)
			return (1);
		create_monitor(&state, &args, &monitor);
		create_thread(&state, thread);
		join_thread(&state, thread);
		pthread_join(monitor, NULL);
		free(thread);
		free_all(&state);
		return (0);
	}
}
