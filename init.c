/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:55:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 07:07:23 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @para: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 * usleep: use millisecd
 * 1 second = 1,000 ms (milliseconds)
 * 1 ms = 1,000 us (microseconds)
 */
void	parsing(t_philo *philo, char **av)
{
	philo->phi_nbr = ft_atoi(av[1]);
	philo->time_die = ft_atoi(av[2]);
	philo->time_eat = ft_atoi(av[3]);
	philo->time_sleep = ft_atoi(av[4]);
	if (av[5])
		philo->min_meal = ft_atoi(av[5]);
	else
		philo->min_meal = -1;
}
void	philo_init(t_philo *philo, t_data *data, pthread_mutex_t *forks, char **av)
{
	int	i;

	i = 0;
	while (i++ < ft_atoi(av[1]))
	{
		philo[i].id_phi = i + 1;
		philo[i].eating = 0;
		philo[i].meal_nbr = 0;
		parsing(&philo[i], av);
		philo[i].start_time = ft_gettime();
		philo[i].last_meal_time = ft_gettime();
		philo[i].print_mtx = &data->print_mtx;
		philo[i].meal_mtx = &data->meal_mtx;
		philo[i].dead_mtx = &data->dead_mtx;
		philo[i].dead = &data->dead_flg;
		philo[i].l_fork = &forks[i]; // for 5th(optional) input
		if (i == 0)
			philo[i].r_fork = &forks[philo[i].phi_nbr - 1]; // a circle
		else
			philo[i].r_fork = &forks[i - 1];
	}
}

// int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
// 	void *(*start_routine)(void *), void *arg)
// // int pthread_mutex_init(pthread_mutex_t *mutex,
// 	const pthread_mutexattr_t *attr)

// data init: init all the data from t_data
// philo_init: init data needed for t_philo (id, num, last eat time, fork...)
// assign_fork(t_philo * philo, t_fork *fork, int pos):
// right_fork = phi_id - 1
// left = [philo_pos + 1] % nbr_philo
// odd&even pick fork differently
// init mutex

// right_fork = phi_id - 1 (==philo_pos)
// left = [philo_pos + 1] % nbr_philo
// odd&even pick fork differently
// pos = id - 1, id ==nbr, pos == INDEX!!
void	data_init(t_data *data, t_philo *philo)
{
	data->dead_flg = 0;
	data->philo = philo;
	pthread_mutex_init(&data->dead_mtx, NULL);
	pthread_mutex_init(&data->print_mtx, NULL);
	pthread_mutex_init(&data->meal_mtx, NULL);
	// mtx_action(&data->dead_mtx, INIT);
	// mtx_action(&data->meal_mtx, INIT);
	// mtx_action(&data->print_mtx, INIT);
}

/**
 * pos = id - 1, id ==nbr, phi_pos == INDEX
 * even philo takes from left (1st) fork
 */
void	ft_forks(int phi_nbr, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	while (i++ < phi_nbr)
		pthread_mutex_init(&forks[i], NULL);
}
