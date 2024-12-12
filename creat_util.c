/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creat_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:18:13 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 18:12:16 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

	// pthread_t monitor;

	// if (pthread_create(&monitor, NULL, &ft_monitor, data->philo) != 0)
	// {
	// 	write(2, "Fail to create thread.\n", 24);
	// 	ft_clean(data, forks);
	// }
	// if (pthread_join(monitor, NULL) != 0)
	// 	ft_clean(data, forks);
void ft_create_thread(t_philo *philo)
{
	int i;
	
	i = 0;
	while (i < philo->phi_nbr)
	{
		if (pthread_create(&philo[i].thread, NULL, &ft_thread_behav,
				&philo[i]) != 0)
			ft_error("Fail to create thread.\n");
		i++;
		usleep(100);
	}
	// if (ft_dead(philo))
	// 	return ;
	i = 0;
	while (i < philo->phi_nbr)
	{
		if (pthread_join(philo[i].thread, NULL) != 0)
			ft_error("Fail to join thread.\n");
		i++;
	}
}

		// while (ft_dead(philo) != 1)
		// 	;
void *ft_thread_behav(void *val)
{
	t_philo *philo;
	
	philo = (t_philo *)val;
	if (philo->phi_nbr == 1 && ft_dead(philo) != 1)
	{
		pthread_mutex_lock(philo->l_fork);
		ft_print_behav("takes a fork", philo, 0);
		// while (ft_dead(philo) != 1)
		// {
		// }
		ft_usleep(philo, philo->time_die);
		pthread_mutex_unlock(philo->l_fork);
	}
	else
	{
		if (philo->phi_id % 2 == 0)
			ft_usleep(philo, 1); //avoid race
		while (1)
		{
			if (ft_dead(philo))
				break ;
			ft_eat(philo);
			ft_sleep(philo);
			ft_think(philo);
		}
	}
	return (NULL);
}

int ft_dead(t_philo *philo)
{
	if (philo->meal_nbr == philo->min_meal)
		return (1);
	pthread_mutex_lock(philo->dead_mtx);
	if (*philo->dead_flg)
	{
		pthread_mutex_unlock(philo->dead_mtx);
		return (1);
	}
	pthread_mutex_unlock(philo->dead_mtx);
	if (ft_gettime() - philo->last_meal_time >= philo->time_die)
	{
		ft_print_behav("died", philo, 1);
		return (1); // or return 1 as dead
	}
	return (0);
}
void *malloc_safe(size_t size)
{
	void *res;

	res = malloc(size);
	if (res == NULL)
		ft_error("Malloc failed.\n");
	return (res);
}
