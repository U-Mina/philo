/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creat_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:18:13 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 14:37:50 by ewu              ###   ########.fr       */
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
	while (i++ < philo->phi_nbr)
	{
		if (pthread_create(&philo[i].thread, NULL, &ft_thread_behav,
				&philo[i]) != 0)
			ft_error("Fail to create thread.\n");
		ft_usleep(100);
	}
	if (ft_dead(philo))
		return ;
	i = 0;
	while (i++ < philo->phi_nbr)
	{
		if (pthread_join(philo[i].thread, NULL) != 0)
			ft_error("Fail to join thread.\n");
	}
}

void *ft_thread_behav(void *val)
{
	t_philo *philo;
	
	philo = (t_philo *)val;
	if (philo->phi_id % 2 == 0) // avoid race
		ft_usleep(1);
	while (1)
	{
		if (ft_dead(philo))
			break ;
		ft_eat(philo);
		ft_sleep(philo);
		ft_think(philo);
	}
	return (val);
}

void *malloc_safe(size_t size)
{
	void *res;

	res = malloc(size);
	if (res == NULL)
		ft_error("Malloc failed.\n");
	return (res);
}
