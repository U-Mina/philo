/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:09:45 by ewu               #+#    #+#             */
/*   Updated: 2024/12/04 21:55:11 by ewu              ###   ########.fr       */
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
 * the argument ft take
 */
typedef struct s_data
{
	long int	n_of_phi;
	long int	time_die;
	long int	time_eat;
	long int	time_think;
	long int	n_of_meal;
	long int	start_time;
	bool		end_dining;
	bool		synch;
	t_fork		*fork;
	t_philo		*philo;
	pthread_t	monitor;
	pthread_mutex_t *mtx; // prevent race condition
}				t_data;

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
typedef struct s_fork
{
	pthread_mutex_t fork;
	//long int		id_fork;
}				t_fork;

typedef struct s_philo
{
	long int	num_phi; // nbr == id, can i merge?
	long int	meal_must_eat;
	long int	last_eat_time; // to keep track of last eat time, not die
	pthread_t	thread_id;
	pthread_mutex_t mtx_phi; //prevent monitor races
	t_fork		*left_fork;
	t_fork		*right_fork;
	t_data		*input;
	bool 		full; // 2 == full, -2 == hungry;
	bool		end_dining;
	bool		sychro; //synchronization finished
}				t_philo;

typedef struct s_status
{
	eat;
	think;
	sleep;
}				t_status;

typedef enum
{
	LOCK,
	UNLOCK,
	INIT,
	CREATE,
	JOIN,
	DETACH
}	ACTION;

typedef enum
{
	MS, //milliseconds
	US //microseconds
}	TIME;

#endif