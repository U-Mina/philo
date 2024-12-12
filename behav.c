/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behav.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:11:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 20:07:15 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @c changed the loc of unlock
 */

void ft_print_behav(char *s, t_philo *philo, int flag)
{
	pthread_mutex_lock(philo->dead_mtx);
	if (!*philo->dead)
	{
		printf("%zu %d %s\n", (ft_gettime() - philo->start_time), philo->phi_id, s);
		if (flag == 1)
			*philo->dead = 1;	
	}
	pthread_mutex_unlock(philo->dead_mtx);
	ft_dead(philo);
}

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */

void	ft_eat(t_philo *philo)
{
	if (ft_dead(philo))
		return ;
	pthread_mutex_lock(philo->r_fork);
	ft_print_behav("takes a fork", philo, 0);
	if (philo->phi_nbr == 1)
	{
		ft_usleep(philo, philo->time_die);
		pthread_mutex_unlock(philo->r_fork);
		return ;
	}
	pthread_mutex_lock(philo->l_fork);
	// if (ft_dead(philo))
	// 	return ;
	ft_print_behav("takes second fork", philo, 0);
	philo->eating = 1;
	ft_print_behav("is eating", philo,0);
	pthread_mutex_lock(philo->meal_mtx);
	philo->last_meal_time = ft_gettime();
	philo->meal_nbr++;
	pthread_mutex_unlock(philo->meal_mtx);
	ft_usleep(philo, philo->time_eat);
	philo->eating = 0;
	// pthread_mutex_lock(philo->dead_mtx);
	// pthread_mutex_unlock(philo->dead_mtx);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
	// if (ft_dead(philo))
	// 	return ;
}

void	ft_sleep(t_philo *philo)
{
	if (ft_dead(philo))
		return ;
	ft_print_behav("is sleeping", philo, 0);
	ft_usleep(philo, philo->time_sleep);
}

void	ft_think(t_philo *philo)
{	
	if (ft_dead(philo))
		return ;
	ft_print_behav("is thinking", philo, 0);
}
