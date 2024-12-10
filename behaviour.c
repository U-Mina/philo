/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behaviour.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 16:16:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 07:25:28 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */
void ft_print_behav(t_philo *philo, int nb, char *s)
{
	size_t tm_pass;
	
	pthread_mutex_lock(philo->print_mtx);
	tm_pass = ft_gettime() - philo->start_time;
	if (!ft_finish(philo))
	{
		printf("%zu %d %s\n", tm_pass, nb, s);
	}
	pthread_mutex_unlock(philo->print_mtx);
}

void	ft_eat(t_philo *philo)
{
	pthread_mutex_lock(philo->r_fork);
	ft_print_behav(philo, philo->id_phi, "takes a fork");
	if (philo->phi_nbr == 1)
	{
		ft_usleep(philo->time_die, philo);
		pthread_mutex_unlock(philo->r_fork);
		return ;
	}
	pthread_mutex_lock(philo->l_fork);
	ft_print_behav(philo, philo->id_phi, "takes second fork");
	philo->eating = 1;
	ft_print_behav(philo, philo->id_phi, "is eating");
	pthread_mutex_lock(philo->meal_mtx);
	philo->last_meal_time = ft_gettime();
	philo->meal_nbr++;
	pthread_mutex_unlock(philo->meal_mtx);
	ft_usleep(philo->time_eat, philo);
	philo->eating = 0;
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
	// finish eating, release fork
}

// void ft_one_eat(t_philo *philo)
// {
// 	mtx_action(philo->r_fork, LOCK);
// 	ft_print_behav(philo, philo->id_phi, "takes a fork");
// 	ft_usleep(philo->time_die, philo);
// 	mtx_action(philo->r_fork, UNLOCK);
// 	// return (NULL);
// }

void	ft_think(t_philo *philo)
{
	ft_print_behav(philo, philo->id_phi, "is thinking");
}

void	ft_sleep(t_philo *philo)
{
	ft_print_behav(philo, philo->id_phi, "is sleeping");
	ft_usleep(philo->time_sleep, philo);
}
