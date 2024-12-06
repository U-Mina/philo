/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:09:45 by ewu               #+#    #+#             */
/*   Updated: 2024/12/06 17:22:21 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdbool.h>
# include <stdlib.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

/**
 * phi_nbr == number of philo
 * meal nbr == the optional input of min_meal
 */
typedef struct s_data
{
	long int		phi_nbr;
	long int		time_die;
	long int		time_eat;
	long int		time_sleep;
	long int		min_meal;
	long int		start_time;
	bool			end;
	bool synchro; // all thread syn-ed?
	t_fork			*fork;
	t_philo			*philo;
	pthread_t		monitor;
	pthread_mutex_t *data_mtx; // prevent race condition
	pthread_mutex_t *behav_mtx;
}					t_data;

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
typedef struct s_fork
{
	pthread_mutex_t	fork;
	long int id_fork; // debug
}					t_fork;

/**
 * id_phi is the number id, start from (index+1)
 * id_phi == nbr_phi
 */
typedef struct s_philo
{
	long int		id_phi;
	// long int		min_meal; in data
	long int last_meal_time; // to keep track of last eat time, not die
	long int		meal_nbr;
	pthread_t		thread_id;
	pthread_mutex_t mtx_phi; // prevent monitor races
	t_fork			*first_fork;
	t_fork			*sed_fork;
	t_data			*data;
	bool full; // 2 == full, -2 == hungry;
	bool			end_dining;
	// bool synch; // synchronization finished
}					t_philo;

typedef enum
{
	EAT,
	SLEEP,
	THINK,
	TAKE_F,
	DIED
}		BEHAV;

// enum for clearer code
typedef enum
{
	CREATE,
	JOIN,
	DETACH,
	INIT,
	LOCK,
	UNLOCK,
	DESTROY
}					ACTION;

typedef enum
{
	MS, // milliseconds
	US  // microseconds
}					TIME;

// error handle and exit
void				ft_error(char *s);

// safe mutex
void				mtx_action(pthread_mutex_t *mtx, int ACTION);

// safe malloc
void				*malloc_safe(size_t size);

// data int and parsing
void				parse_input(t_data *data, char **av);
void				ft_init(t_data *data);
void				ft_take_fork(t_philo *philo, t_fork *fork, int phi_pos);

// thread synchro
void				ft_check_syn(t_data *data);

// timestamp
long				timestamp(long TIME);
void				ft_usleep(long usec, t_data *data);

// philo utils
void				ft_preparation(t_data *data);
void				ft_one_philo(void);
void				*ft_dining(void *data);
void				ft_thread_monitor(void);
bool				ft_finish(t_data *data);

//philo behav
void ft_print_behav(t_philo *philo, BEHAV);

#endif