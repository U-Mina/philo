/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:45:37 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 15:12:45 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @para: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
void	parsing(t_philo *philo, char **av)
{
	philo->phi_nbr = ft_atoi(av[1]);
	philo->time_die = ft_atoi(av[2]);
	philo->time_eat = ft_atoi(av[3]);
	philo->time_sleep = ft_atoi(av[4]);
	if (av[5])
		philo->min_meal = ft_atoi(av[5]);
	else
		philo->min_meal = -1;
}

void	philo_init(t_philo *philo, t_data *data, pthread_mutex_t *forks,
		char **av)
{
	int i;

	i = 0;
	while (i < ft_atoi(av[1]))
	{
		philo[i].phi_id = i + 1;
		philo[i].eating = 0;
		philo[i].meal_nbr = 0;
		parsing(&philo[i], av);
		philo[i].dead = &data->dead_flg;
		philo[i].start_time = ft_gettime();
		philo[i].last_meal_time = ft_gettime();
		philo[i].print_mtx = &data->print_mtx;
		philo[i].meal_mtx = &data->meal_mtx;
		philo[i].dead_mtx = &data->dead_mtx;
		philo[i].l_fork = &forks[i]; // for 5th(optional) input
		if (i == 0)
			philo[i].r_fork = &forks[philo[i].phi_nbr - 1]; // a circle
		else
			philo[i].r_fork = &forks[i - 1];
	}
}

void data_init(t_data *data, t_philo *philo)
{
	data->dead_flg = 0;
	data->philo = philo;
	pthread_mutex_init(&data->dead_mtx, NULL);
	pthread_mutex_init(&data->print_mtx, NULL);
	pthread_mutex_init(&data->meal_mtx, NULL);
}

void forks(int phi_nbr, pthread_mutex_t *forks)
{
	int i;

	i = 0;
	while (i < phi_nbr)
	{
		pthread_mutex_init(&forks[i], NULL);
		i++;
	}
}
