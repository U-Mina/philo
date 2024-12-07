/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:55:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/07 21:53:22 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(*start_routine)(void *), void *arg)
// int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)

//data init: init all the data from t_data
//philo_init: init data needed for t_philo (id, num, last eat time, fork...)
//assign_fork(t_philo * philo, t_fork *fork, int pos):
// right_fork = phi_id - 1
//left = [philo_pos + 1] % nbr_philo
//odd&even pick fork differently
//init mutex

// right_fork = phi_id - 1 (==philo_pos)
//left = [philo_pos + 1] % nbr_philo
//odd&even pick fork differently
//pos = id - 1, id ==nbr, pos == INDEX!!
void ft_init(t_data *data)
{
	int i;

	i = 0;
	data->synchro = false; //thread not synchroed
	data->end = false;
	data->philo = malloc_safe(sizeof(t_data) * (data->phi_nbr));
	data->fork = malloc_safe(sizeof(t_fork) * (data->phi_nbr));
	mtx_action(data->data_mtx, INIT);
	mtx_action(data->behav_mtx, INIT);
	while (i++ < data->phi_nbr)
	{
		mtx_action(&data->fork[i].fork, INIT);
		data->fork[i].id_fork = i; //debug usage
		data->wk_nbr = 0;
		mtx_action(&philo->mtx_phi, INIT); // pass the adress?
	}
	philo_init(data);
}

static void philo_init(t_data *data)
{
	int i;
	t_philo *philo;

	i = 0;
	while (i++ < data->phi_nbr)
	{
		philo = data->philo + i; // trace back? & needed?
		philo->id_phi = i + 1;
		philo->full = false;
		philo->meal_nbr = 0; //for 5th(optional) input
		philo->data = data;
		philo->meal_nbr = 0; //for 5th(optional) input
		
		mtx_action(data->data_mtx, INIT);
		mtx_action(data->behav_mtx, INIT);
		mtx_action(&philo->mtx_phi, INIT); // pass the adress?
		
		ft_take_fork(philo, data->fork, i);
	}
}

/**
* pos = id - 1, id ==nbr, phi_pos == INDEX
* even philo takes from left (1st) fork
*/
void ft_take_fork(t_philo * philo, t_fork *fork, int phi_pos)
{
	int phi_nbr;
	
	phi_nbr = philo->data->phi_nbr;
	if ((philo->id_phi) % 2 == 0) // even , left first, then right
	{
		philo->first_fork = &fork[phi_pos];
		philo->sed_fork = &fork[(phi_pos + 1) % phi_nbr];
	}
	else if ((philo->id_phi) % 2 != 0) // odd
	{
		philo->first_fork = &fork[(phi_pos + 1) % phi_nbr];
		philo->sed_fork = &fork[phi_pos];
	}
}
 