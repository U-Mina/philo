/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:54:39 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 21:46:04 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @para: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 * usleep: use millisecd
 * 1 second = 1,000 ms (milliseconds)
 * 1 ms = 1,000 us (microseconds)
 */
void	parsing(t_philo *philo, char **av)
{
	philo->phi_nbr = ft_atoi(av[1]);
	philo->time_die = ft_atoi(av[2]) * 1000;
	philo->time_eat = ft_atoi(av[3]) * 1000;
	philo->time_sleep = ft_atoi(av[4]) * 1000;
	if (av[5])
		philo->min_meal = ft_atoi(av[5]);
	else
		philo->min_meal = -1;
}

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
	if (ac == 5 || ac == 6)
	{
		parsing(philo, av);
		philo_init(philo, &data, forks);
		data_init(&data, philo);
		ft_forks(philo, forks);
		thread_create(&data);
		ft_clean(&data, forks);
	}
	else
		ft_error("Invali input of Parameter.\n");
}

		// //do smth
		// (1) ft_parse input (str to nbr?)
		// 	+ ft_atol(chat *s)
		// 	+ check int min/max
		// 	+ timestamp;
		// (2) data init
		// (3) execution
		// (4) clean