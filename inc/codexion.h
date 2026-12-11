/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:51:54 by nda-roch          #+#    #+#             */
/*   Updated: 2026/12/11 17:17:00 by nda-roch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <time.h>
# include <unistd.h>

# define MS_PER_SEC 1000
# define US_PER_MS 1000
# define NS_PER_MS 1000000
# define ONE_MS 1000

# define ARG_COUNT 9
# define LAST_NUMERIC_ARG 7
# define MAX_LLONG_DIGITS 19

typedef enum scheduler_ops
{
	FIFO,
	EDF
}								t_scheduler;

typedef struct s_args			t_args;
typedef struct s_entry			t_entry;
typedef struct s_heap			t_heap;
typedef struct s_dongle			t_dongle;
typedef struct s_coder			t_coder;
typedef struct s_shared_state	t_shared_state;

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

struct							s_entry
{
	t_coder						*coder;
	long long					arrival_n;
};

struct							s_heap
{
	int							capacity;
	t_entry						*items;
	int							size;
	t_scheduler					scheduler_type;
};

struct							s_dongle
{
	int							is_held;
	int							is_sim_stop;
	long long					time_to_free;
	pthread_mutex_t				mutex;
	pthread_cond_t				coders_waiting;
	long long					dongle_cooldown;
	long long					arrival_count;
	t_heap						heap;
};

struct							s_coder
{
	int							id;
	t_dongle					*left_d;
	t_dongle					*right_d;
	long long					last_compile_start;
	int							compile_count;
	long long					time_to_burnout;
	long long					time_to_compile;
	long long					time_to_debug;
	long long					time_to_refactor;
	t_shared_state				*state;
};

struct							s_shared_state
{
	t_coder						*coders;
	int							sim_running;
	t_dongle					*dongles;
	pthread_mutex_t				log_mutex;
	pthread_mutex_t				state_mutex;
	long long					start_time;
	int							n_coders;
	int							number_of_compiles_required;
};
/* dongle */
int								take_dongle(t_dongle *dongle, t_coder *coder);
void							release_dongle(t_dongle *dongle);
int								dongle_ready(t_dongle *dongle, t_coder *coder);
int								is_next_in_heap(t_dongle *dongle,
									t_coder *coder);
void							wait_for_dongle(t_dongle *dongle,
									t_coder *coder);

/* coder */
int								take(t_coder *coder);
void							compile(t_coder *coder);
void							debug_and_refactor(t_coder *coder);
int								is_running(t_shared_state *state);
void							*start_thread(void *arg);

/* coder utils */
int								print_take(t_coder *coder);
int								take_and_log(t_coder *coder, t_dongle *dongle);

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
int								init_dongles(t_shared_state *state,
									t_args *args);
int								init_coders(t_shared_state *state,
									t_args *args);
int								init_all(t_shared_state *state, t_args *args);

/* monitor */
int								is_burnout(t_coder *coder);
void							sim_stop(t_shared_state *state);
void							*run_sim(void *arg);

/* log */
void							print_log(t_shared_state *state, int id,
									char *msg);
int								get_id(t_shared_state *state);

/* utils  */
long long						long_atoi(const char *str);
void							free_heap(t_heap *heap);
long long						get_time(void);
void							free_all(t_shared_state *state);
t_dongle						*get_first_dongle(t_coder *coder);

#endif
