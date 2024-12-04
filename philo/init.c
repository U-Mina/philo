/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:55:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/04 16:42:55 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//data init: init all the data from t_data
//philo_init: init data needed for t_philo (id, num, last eat time, fork...)
//assign_fork(t_philo * philo, t_fork *fork, int pos):
// right_fork = phi_id - 1
//left = [philo_pos + 1] % nbr_philo
//odd&even pick fork differently
//init mutex


int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
					void *(*start_routine)(void *), void *arg)
{
	
}

int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)
{
	
}

// right_fork = phi_id - 1
//left = [philo_pos + 1] % nbr_philo
//odd&even pick fork differently
static void assign_fork(t_philo * philo, t_fork *fork, int phi_pos)
{
	int phi_nbr;
	phi_nbr = philo->nbr_phi;
	//pos = id - 1, id ==nbr, pos == INDEX!!
	if ((philo->id) % 2 == 0) // even , left first, then right
	{
		philo->left_fork = id - 1;
		philo->right_fork = [philo_pos + 1] % nbr_philo
	}
	else if ((philo->id) % 2 != 0) // odd
	{
		philo->right_fork = [philo_pos + 1] % nbr_philo	
		philo->left_fork = id - 1;
	}
}