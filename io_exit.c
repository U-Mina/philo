/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 15:16:59 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 20:08:59 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void ft_error(char *s)
{
	printf("%s", s);
	exit(EXIT_FAILURE);
}

void ft_clean(t_data *data, pthread_mutex_t *forks)
{
	int i;

	i = 0;
	pthread_mutex_destroy(&data->dead_mtx);
	pthread_mutex_destroy(&data->print_mtx);
	pthread_mutex_destroy(&data->meal_mtx);
	while (i < data->philo->phi_nbr)
	{
		pthread_mutex_destroy(&forks[i]);
		// pthread_mutex_destroy(philo[i].l_fork);
		// pthread_mutex_destroy(philo[i].r_fork);
		i++;
		// pthread_mutex_destroy(&forks[i]);
	}
	// free(data->dead_flag); //?
	// free(forks);
	//free(dead_mtx); // or add another var: dead
	//free(philo);
}
