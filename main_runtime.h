/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_runtime.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_RUNTIME_H
# define MAIN_RUNTIME_H
# include "codexion.h"

typedef struct s_runtime
{
	t_data				*data;
	t_dongle			*dongles;
	t_queue				*queues;
	pthread_t			*threads;
	pthread_mutex_t		*locks;
	pthread_cond_t		*states;
	pthread_mutex_t		shared[4];
	pthread_t			monitor;
	int					stop;
	int					count;
	int					shared_ready;
	int					dongles_ready;
	int					threads_started;
}	t_runtime;

int				allocate_runtime(t_runtime *r, int n);
int				init_runtime(t_runtime *r, t_data *config);
int				init_shared(t_runtime *r);
int				init_dongles(t_runtime *r);
void			cleanup_runtime(t_runtime *r);
int				run_runtime(t_runtime *r);
#endif
