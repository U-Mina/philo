/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behav.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:11:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 21:54:27 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @c changed the loc of unlock
 */

void ft_print_behav(int phi_id, char *s, t_philo *philo)
{
	pthread_mutex_lock(philo->print_mtx);
	if (!ft_dead(philo))
	{
		printf("%d, %s %zu\n", phi_id, s, (ft_gettime() - philo->start_time));
	}
	pthread_mutex_unlock(philo->print_mtx);
	//ft_dead(philo);
}

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */

void	ft_eat(t_philo *philo)
{
	// if (ft_dead(philo))
	// 	return ;
	pthread_mutex_lock(philo->r_fork);
	ft_print_behav(philo->phi_id, "takes a fork", philo);
	if (philo->phi_id == 1)
	{
		ft_usleep(philo, philo->time_die);
		pthread_mutex_unlock(philo->r_fork);
		return ;
	}
	// if (ft_dead(philo))
	// 	return ;
	pthread_mutex_lock(philo->l_fork);
	ft_print_behav(philo->phi_id, "takes second fork", philo);
	philo->eating = 1;
	ft_print_behav(philo->phi_id, "is eating", philo);
	pthread_mutex_lock(philo->meal_mtx);
	philo->meal_nbr++;
	philo->last_meal_time = ft_gettime();
	pthread_mutex_unlock(philo->meal_mtx);
	ft_usleep(philo, philo->time_eat);
	philo->eating = 0;
	// pthread_mutex_lock(philo->dead_mtx);
	// pthread_mutex_unlock(philo->dead_mtx);
	// if (ft_dead(philo))
	// 	return ;
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}

void	ft_sleep(t_philo *philo)
{
	// if (ft_dead(philo))
	// 	return ;
	ft_print_behav(philo->phi_id, "is sleeping", philo);
	ft_usleep(philo, philo->time_sleep);
}

void	ft_think(t_philo *philo)
{	
	// if (ft_dead(philo))
	// 	return ;
	// ft_usleep(philo, 5);
	ft_print_behav(philo->phi_id, "is thinking", philo);
}
