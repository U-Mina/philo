/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:54:39 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 06:48:08 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
int main(int ac, char **av)
{
	t_data data;
	t_philo *philo;
	pthread_mutex_t *forks;

	philo = NULL;
	forks = NULL;
	if (ac != 5 && ac != 6)
	{
		ft_error("Invali input of Parameter.\n");
	}
	// if (!ft_check_input())
	// parsing(philo, av);
	data_init(&data, philo);
	ft_forks(philo, forks);
	philo_init(philo, &data, forks, av);
	thread_create(&data, forks);
	ft_clean(&data, forks);
	return (0);
}

		// //do smth
		// (1) ft_parse input (str to nbr?)
		// 	+ ft_atol(chat *s)
		// 	+ check int min/max
		// 	+ timestamp;
		// (2) data init
		// (3) execution
		// (4) clean