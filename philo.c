/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:46:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 12:32:17 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int main(int ac, char **av)
{
	t_philo *philo;
	pthread_mutex_t *dead_mtx;
	pthread_mutex_t *forks;

	if (ac != 5 && ac != 6)
		ft_error("Invalid number of parameter.\n");
	if (!ft_check_input(av))
		ft_error("Invalid parameter input.\n");
	philo = malloc_safe(sizeof(t_philo) * ft_atoi(av[1]));
	forks = malloc_safe(sizeof(pthread_mutex_t)* ft_atoi(av[1]));
	dead_mtx = malloc_safe(sizeof(pthread_mutex_t));
	// if (philo == NULL || forks == NULL || dead_mtx == NULL)
	// 	return (1);
	data_init(philo, av);
	lock_init(philo, forks, dead_mtx);
	ft_create_thread(philo);
	ft_clean(philo, forks, dead_mtx);
	return (0);
}
//check_input
	// if (ft_check_input(av))
	// 	return (1);
//check_valid