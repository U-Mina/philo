/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:09:45 by ewu               #+#    #+#             */
/*   Updated: 2024/12/02 14:55:26 by ewu              ###   ########.fr       */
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

typedef struct s_fork
{
	int		left_f;
	int		right_f;
	bool	left_ok;
	bool	right_ok;
}			t_fork;

typedef struct s_state
{
	bool	eat;
	bool	sleep;
	bool	think;
}			t_state;

typedef struct s_philo
{
	int		np;
	int		left_pho;
	int		right_pho;
	int		num_fork;
	pthread_t num_phi[];
	// int		eat_times;
}			t_philo;

typedef struct s_time
{
	time_t	t_eat;
	time_t	t_sleep;
	time_t	t_think;
	time_t	t_die;
}			t_time;

#endif