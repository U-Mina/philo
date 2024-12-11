/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 15:13:54 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 15:34:19 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// void *ft_monitor(void *val)
// {
// 	t_philo *philo;

// 	philo = (t_philo *)val;
// 	while (1)
// 	{
// 		if (ft_dead(philo))
// 			break ;
// 	}
// 	return (NULL);
// }

// int ft_dead(t_philo *philo)
// {
// 	if (philo->meal_nbr >= philo->min_meal)
// 		return (1);
// 	pthread_mutex_lock(philo->dead_mtx);
// 	if (*philo->dead_flg)
// 	{
// 		pthread_mutex_unlock(philo->dead_mtx);
// 		return (1);
// 	}
// 	pthread_mutex_unlock(philo->dead_mtx);
// 	if (ft_gettime() - philo->last_meal_time >= philo->time_die)
// 	{
// 		ft_print_behav(philo, philo->phi_id, "died\n");
// 		return (1); // or return 1 as dead
// 	}
// 	return (0);
// }

// int ft_finish(t_philo *philo)
// {
// 	pthread_mutex_lock(philo->dead_mtx);
// 	if (*philo->dead == 1)
// 	{
// 		pthread_mutex_unlock(philo->dead_mtx);
// 		return (1);
// 	}
// 	pthread_mutex_unlock(philo->dead_mtx);
// 	return (0);
// }

// int check_all_died(t_philo *philo)
// {
// 	int i;

// 	i = 0;
// 	while (i < philo[0].phi_nbr)
// 	{
// 		if (ft_dead(&philo[i]))
// 		{
// 			ft_print_behav(&philo[i], philo[i].phi_id, "died");
// 			pthread_mutex_lock(philo[0].dead_mtx);
// 			*philo->dead = 1;
// 			pthread_mutex_unlock(philo[0].dead_mtx);
// 			return (2);
// 		}
// 		i++;
// 	}
// 	return (0);
// }

// int reach_min_meal(t_philo *philo)
// {
// 	int i;
// 	int finsh_nbr;

// 	i = 0;
// 	finsh_nbr = 0;
// 	if (philo[0].min_meal == -1)
// 		return (0);
// 	while (i < philo[0].phi_nbr)
// 	{
// 		pthread_mutex_lock(philo[i].meal_mtx);
// 		if (philo[i].meal_nbr >= philo[i].min_meal)
// 			finsh_nbr++;
// 		pthread_mutex_unlock(philo[i].meal_mtx);
// 		i++;
// 	}
// 	if (finsh_nbr == philo[0].phi_nbr)
// 	{
// 		pthread_mutex_lock(philo[0].dead_mtx);
// 		*philo->dead = 1;
// 		pthread_mutex_unlock(philo[0].dead_mtx);
// 		return (2);
// 	}
// 	return (0);
// }
