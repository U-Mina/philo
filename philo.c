/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:46:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 15:13:37 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int main(int ac, char **av)
{
	t_philo philo[INT_MAX];
	t_data data[INT_MAX];
	pthread_mutex_t forks[INT_MAX];
	
	if (ac != 5 && ac != 6)
		ft_error("Invalid number of parameter.\n");
	if (ft_check_input(av))
		return (1);
	data_init(&data, philo);
	ft_forks(ft_atoi(av[1]), forks);
	philo_init(philo, &data, forks, av);
	thread_create(&data, forks);
	ft_clean(&data, forks);
	return (0);
}
//check_input
//check_valid