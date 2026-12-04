/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:51:54 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/04 10:10:06 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef enum scheduler_ops
{
	FIFO,
	EDF
}								t_scheduler;

struct							s_args
{
	int							number_of_coders;
	long long					time_to_burnout;
	long long					time_to_compile;
	long long					time_to_debug;
	long long					time_to_refactor;
	int							number_of_compiles_required;
	long long					dongle_cooldown;
	t_scheduler					scheduler;
};

typedef struct s_args			t_args;

struct							s_dongle
{
	int							id;
	int							is_held;
	long long					time_to_free;
	pthread_mutex_t				mutex;
	pthread_cond_t				coders_waiting;
};

typedef struct s_dongle			t_dongle;

struct							s_coder
{
	int							id;
	t_dongle					*left_d;
	t_dongle					*right_d;
	long long					last_compile_start;
	int							compile_count;
	long long					time_to_burnout;
};

typedef struct s_coder			t_coder;

struct							s_entry
{
	t_coder						*coder;
	long long					arrival_n;
};

typedef struct s_entry			t_entry;

struct							s_heap
{
	int							capacity;
	t_entry						*items;
	int							size;
	t_scheduler					scheduler_type;
};

typedef struct s_heap			t_heap;

struct							s_shared_state
{
	t_coder						*coders;
	int							sim_running;
	t_dongle					*dongles;
	pthread_mutex_t				log_mutex;
	pthread_mutex_t				state_mutex;
	long long					start_time;
	int							n_coders;
};

typedef struct s_shared_state	t_shared_state;

/* parser  */
int								parser(int argc, char **argv, t_args *args);
int								is_digit(char **argv);
int								check_long_overflow(char *str);
int								write_into_fields(char **argv, t_args *args);

/* heap */
int								heap_init(t_heap *heap, int capacity,
									t_scheduler scheduler);
int								compare(t_entry *entry1, t_entry *entry2,
									t_heap *heap);
void							swap(t_heap *heap, int pos1, int pos2);
void							push(t_heap *heap, t_entry *entry);
t_entry							pop(t_heap *heap);

/* heap utils*/
long long						calc_deadline(t_entry *entry);
int								compare_arrival(t_entry *entry1,
									t_entry *entry2);
int								get_child(int i, int first);

int								get_smaller_child(t_heap *heap, int child1,
									int child2);
t_entry							extract_top(t_heap *heap);

/* init */
int								init_mutexes(t_shared_state *state);
int								init_dongles(t_shared_state *state);
int								init_coders(t_shared_state *state,
									t_args *args);

/* utils  */
long long						long_atoi(const char *str);
void							free_heap(t_heap *heap);
long long						get_time(void);

#endif
