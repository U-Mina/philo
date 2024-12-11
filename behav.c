/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behav.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:11:23 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 16:07:52 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void ft_print_behav(t_philo *philo, int id, char *s)
{
	size_t tm;
	
	pthread_mutex_lock(philo->dead_mtx);
	tm = ft_gettime() - philo->start_time;
	if (!*philo->dead_flg)
		printf("%zu %d %s", tm, id, s);
	pthread_mutex_unlock(philo->dead_mtx);
	// ft_dead(philo);
}

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */

void	ft_eat(t_philo *philo)
{
	if (ft_dead(philo))
		return ;
	pthread_mutex_lock(philo->l_fork);
	ft_print_behav(philo, philo->phi_id, "takes a fork");
	pthread_mutex_lock(philo->r_fork);
	if (ft_dead(philo))
		return ;
	ft_print_behav(philo, philo->phi_id, "takes second fork");
	pthread_mutex_lock(philo->dead_mtx);
	philo->meal_nbr++;
	pthread_mutex_unlock(philo->dead_mtx);
	ft_print_behav(philo, philo->phi_id, "is eating");
	ft_usleep(philo, philo->time_eat);
	pthread_mutex_lock(philo->dead_mtx);
	philo->last_meal_time = ft_gettime();
	pthread_mutex_unlock(philo->dead_mtx);
	if (ft_dead(philo))
		return ;
}

void	ft_sleep(t_philo *philo)
{
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
	if (ft_dead(philo))
		return ;
	ft_print_behav(philo, philo->phi_id, "is sleeping");
	ft_usleep(philo, philo->time_sleep);
}

void	ft_think(t_philo *philo)
{	
	if (ft_dead(philo))
		return ;
	ft_print_behav(philo, philo->phi_id, "is thinking");
}
