/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behav.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:11:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 14:30:36 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */

void	ft_eat(t_philo *philo)
{
	pthread_mutex_lock(philo->r_fork);
	ft_print_behav(philo, philo->phi_id, "takes a fork");
	if (philo->phi_nbr == 1)
	{
		ft_usleep(philo->time_die);
		pthread_mutex_unlock(philo->r_fork);
		return ;
	}
	pthread_mutex_lock(philo->l_fork);
	ft_print_behav(philo, philo->phi_id, "takes second fork");
	pthread_mutex_lock(philo->dead_mtx);
	philo->meal_nbr++;
	pthread_mutex_unlock(philo->dead_mtx);
	ft_print_behav(philo, philo->phi_id, "is eating");
	ft_usleep(philo->time_eat);
	pthread_mutex_lock(philo->dead_mtx);
	philo->last_meal_time = ft_gettime();
	pthread_mutex_unlock(philo->dead_mtx);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}

void	ft_sleep(t_philo *philo)
{
	if (ft_dead(philo))
		return ;
	ft_print_behav(philo, philo->phi_id, "is sleeping");
	ft_usleep(philo->time_sleep);
}

void	ft_think(t_philo *philo)
{	
	if (ft_dead(philo))
		return ;
	ft_print_behav(philo, philo->phi_id, "is thinking");
}
