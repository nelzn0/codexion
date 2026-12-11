/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:31:44 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 15:22:07 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/codexion.h"

void	create_monitor(t_shared_state *state, t_args *args, pthread_t *monitor)
{
	state->number_of_compiles_required = args->number_of_compiles_required;
	state->sim_running = 1;
	pthread_create(monitor, NULL, run_sim, state);
}

int	create_thread(t_shared_state *state, pthread_t *thread)
{
	int	valid_thread_count;

	valid_thread_count = 0;
	while (valid_thread_count < (state->n_coders))
	{
		if (pthread_create(&thread[valid_thread_count], NULL, start_thread,
				&state->coders[valid_thread_count]) == 0)
			valid_thread_count++;
		else
			break ;
	}
	return (valid_thread_count);
}

void	join_thread(int valid_threads, pthread_t *thread)
{
	int	i;

	i = 0;
	while (i < valid_threads)
	{
		pthread_join(thread[i], NULL);
		i++;
	}
}

void	run_threads(t_shared_state *state, pthread_t *thread, pthread_t monitor)
{
	int	valid_threads;

	valid_threads = 0;
	valid_threads = create_thread(state, thread);
	if (valid_threads < state->n_coders)
		sim_stop(state);
	join_thread(valid_threads, thread);
	pthread_join(monitor, NULL);
}

int	main(int argc, char **argv)
{
	t_args			args;
	t_shared_state	state;
	pthread_t		*thread;
	pthread_t		monitor;

	if (parser(argc, argv, &args) == 1)
		return (1);
	else
	{
		state.n_coders = args.number_of_coders;
		if (init_all(&state, &args) == 1)
			return (1);
		thread = malloc(sizeof(pthread_t) * state.n_coders);
		if (thread == NULL)
			return (1);
		create_monitor(&state, &args, &monitor);
		run_threads(&state, thread, monitor);
		free(thread);
		free_all(&state);
		return (0);
	}
}
