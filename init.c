/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:45:37 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 16:31:31 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_check_input(char **av)
{
	int	i;
	int	j;

	i = 1;
	while (av[i])
	{
		j = 0;
		while (av[i][j])
		{
			if (av[i][j] <= '0' || av[i][j] >= '9')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

void	data_init(t_philo *philo, char **av)
{
	int	i;
	int	*dead_flg;

	i = 0;
	dead_flg = malloc_safe(sizeof(int));
	*dead_flg = 0;
	while (i < ft_atoi(av[1]))
	{
		philo[i].phi_id = i + 1;
		philo[i].phi_nbr = ft_atoi(av[1]);
		philo[i].time_die = ft_atoi(av[2]);
		philo[i].time_eat = ft_atoi(av[3]);
		philo[i].time_sleep = ft_atoi(av[4]);
		if (av[5])
			philo[i].min_meal = ft_atoi(av[5]);
		else
			philo[i].min_meal = -1;
		philo[i].meal_nbr = 0;
		philo[i].start_time = ft_gettime();
		philo[i].last_meal_time = ft_gettime();
		philo[i].dead_flg = dead_flg;
		i++;
	}
}

void	lock_init(t_philo *philo, pthread_mutex_t *forks,
		pthread_mutex_t *dead_mtx)
{
	int phi_pos;
	int i;

	phi_pos = 0;
	while (phi_pos < philo->phi_nbr)
	{
		philo[phi_pos].l_fork = &forks[phi_pos];
		philo[phi_pos].r_fork = &forks[(phi_pos + 1) % philo->phi_nbr];
		phi_pos++;
	}
	i = 0;
	while (i < philo->phi_nbr)
	{
		pthread_mutex_init(philo[i].l_fork, NULL);
		pthread_mutex_init(philo[i].r_fork, NULL);
		philo[i].dead_mtx = dead_mtx;
		i++;
	}
	pthread_mutex_init(philo->dead_mtx, NULL);
}

// void ft_forks(int phi_nbr, pthread_mutex_t *forks)
// {
// 	int i;

// 	i = 0;
// 	while (i < phi_nbr)
// 	{
// 		pthread_mutex_init(&forks[i], NULL);
// 		i++;
// 	}
// }

/**
 * @para: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
// void	parsing(t_philo *philo, char **av)
// {
// }

// void data_init(t_philo *philo, char **av)
// {
// 	int *dead_flg;

// 	dead_flg = malloc(sizeof(int));
// 	*dead_flg = 0;
// 	pthread_mutex_init(&data->dead_mtx, NULL);
// 	pthread_mutex_init(&data->print_mtx, NULL);
// 	pthread_mutex_init(&data->meal_mtx, NULL);
// }