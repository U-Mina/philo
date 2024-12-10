/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behav.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:11:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 16:17:35 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */

ft_eat(t_philo *philo)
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
	philo->eating = 1;
	ft_print_behav(philo, philo->phi_id, "is eating");
	pthread_mutex_lock(philo->meal_mtx);
	philo->last_meal_time = ft_gettime();
	philo->meal_nbr++;
	pthread_mutex_unlock(philo->meal_mtx);
	ft_usleep(philo->time_eat);
	philo->eating = 0;
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}

void	ft_sleep(t_philo *philo)
{
	ft_print_behav(philo, philo->phi_id, "is sleeping");
	ft_usleep(philo->time_sleep);
}

void	ft_think(t_philo *philo)
{
	ft_print_behav(philo, philo->phi_id, "is thinking");
}
