/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creat_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 16:18:13 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 16:31:15 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int ft_create_thread(t_data *data, pthread_mutex_t *forks)
{
	int i;
	int monitor;

	if (pthread_create(&monitor, NULL, &ft_monitor, data->philo) != 0)
	{
		write(2, "Fail to create thread.\n", 24);
		ft_clean(data, forks);
	}
	i = 0;
	while (i < data->philo[0].phi_nbr)
	{
		if (pthread_create(&data->philo[i].thread, NULL, &ft_thread_behav,
				&data->philo[i]) != 0)
		{
			write(2, "Fail in creating thread.\n", 26);
			ft_clean(data, forks);
		}
		i++;
	}
	i = 0;
	if (pthread_join(monitor, NULL) != 0)
		ft_clean(data, forks);
	while (i < data->philo[0].phi_nbr)
	{
		if (pthread_join(data->philo[i].thread, NULL) != 0)
			ft_clean(data, forks);
		i++;
	}
	return (0);
}

void *ft_thread_behav(void *val)
{
	t_philo *philo;
	
	philo = (t_philo *)val;
	if (philo->phi_id % 2 == 0) // avoid race
		ft_usleep(1);
	while (!ft_finish(philo))
	{
		ft_eat(philo);
		ft_sleep(philo);
		ft_think(philo);
	}
	return (val);
}

