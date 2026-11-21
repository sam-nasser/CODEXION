/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H

# define CODEXION_H

# define FIFO 0
# define EDF 1
# define INT_MAX 2147483647

# include <pthread.h>
# include <stdlib.h>
# include <string.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/time.h>

typedef struct s_request
{
	int					id;
	long				priority;
	long				sequence;
}	t_request;

typedef struct s_queue
{
	t_request			*queue;
	int					count;
	long				next_sequence;
}	t_queue;

typedef struct s_dongle
{
	int					available;
	int					stopping;
	long				cooldown_until;
	pthread_mutex_t		*lock;
	pthread_cond_t		*state;
	t_queue				*queue;
}	t_dongle;

typedef struct s_data
{
	int					id;
	long				simulation_time;
	int					*stop_simulation;
	char				*message;
	long				last_compile_start;
	int					compile_count;
	pthread_mutex_t		*log_mutex;
	pthread_mutex_t		*stop_mutex;
	pthread_mutex_t		*state_mutex;
	pthread_mutex_t		*compile;
	t_dongle			*left_dongle;
	t_dongle			*right_dongle;
	/* function arguments */
	int					number_of_coders;
	int					time_to_burnout;
	int					time_to_compile;
	int					time_to_debug;
	int					time_to_refactor;
	int					number_of_compiles_required;
	int					dongle_cooldown;
	int					scheduler;
}	t_data;

/* functions */
void			log_state(t_data *data, char *message);
void			set_stop(t_data *data, int value);
long			get_time_in_ms(void);
void			monitor(t_data *data);
void			*monitor_routine(void *arg);
int				get_stop(t_data *data);
void			set_last_compile(t_data *data);
void			compiles_required(t_data *data);
int				take_dongle(t_dongle *dongle, t_data *data);
int				release_dongle(t_dongle *dongle, t_data *data);
int				coder_routine(t_data *data);
void			*compiling(void *arg);
void			wake_all_coders(t_data *data);
void			stop_all_dongles(t_data *data);
long			get_deadline(t_data *data);
int				must_wait(t_dongle *dongle, t_data *data);
void			ms_to_timespec(long ms, struct timespec *ts);
int				wait_for_dongle(t_dongle *dongle, t_data *data);
int				finish_dongle_wait(t_dongle *dongle, t_data *data);
int				take_left_first(t_data *data);
void			compile_code(t_data *data);
int				take_right_first(t_data *data);
void			*compiling(void *arg);
int				higher_priority(t_request a, t_request b, int scheduler);
void			sift_up(t_request *heap, int i, int scheduler);
void			sift_down(t_request *heap, int count, int i, int scheduler);
int				smallest_child(t_request *heap, int count, int i,
					int scheduler);
void			enqueue(t_queue *queue, int id, long deadline, int scheduler);
void			dequeue(t_queue *queue, int scheduler);
void			remove_from_queue(t_queue *queue, int coder_id, int scheduler);
int				check_burnout(t_data *data);
void			interruptible_sleep(t_data *data, long duration);
int				parse_positive_int(char *str, int *result, int allow_zero);
int				parse_scheduler(char *str, int *scheduler);
int				parse_arguments(int argc, char **argv, t_data *config);
int				single_coder(t_data *data);

#endif
