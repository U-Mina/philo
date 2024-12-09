/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:55:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 21:38:41 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	philo_init(t_philo *philo, t_data *data, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	while (i++ < philo->phi_nbr)
	{
		philo->id_phi = i + 1;
		philo->full = false;
		philo->meal_nbr = 0; // for 5th(optional) input
		philo->start_time = ft_gettime(MS);
		philo->last_meal_time = ft_gettime(MS);
		philo[i].print_mtx = data->print_mtx;
		philo[i].meal_mtx = data->meal_mtx;
		philo[i].dead_mtx = data->dead_mtx;
		philo[i].dead = &data->dead;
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
	data->dead = false;
	data->philo = philo;
	mtx_action(data->dead_mtx, INIT);
	mtx_action(data->meal_mtx, INIT);
	mtx_action(philo->dead_mtx, INIT);
}

/**
 * pos = id - 1, id ==nbr, phi_pos == INDEX
 * even philo takes from left (1st) fork
 */
void	ft_forks(t_philo *philo, pthread_mutex_t *forks)
{
	int	i;
	int	phi_nbr;

	i = 0;
	phi_nbr = philo->phi_nbr;
	while (i++ < phi_nbr)
		mtx_action(&forks[i], INIT);
}
