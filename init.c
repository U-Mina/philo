/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:45:37 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 20:10:59 by ewu              ###   ########.fr       */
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
			if (av[i][j] < '0' || av[i][j] > '9')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_atoi(char *s)
{
	unsigned long res;
	int sign;
	int i;
	
	res = 0;
	i = 0;
	sign = 1;
	while ((s[i] >= 9 && s[i] <= 13) || s[i] == ' ')
		i++;
	if (s[i] == '-')
		sign = -1;
	if (s[i] == '-' || s[i] == '+')
		i++;
	while (s[i] >= '0' && s[i] <= '9')
	{
		res = res * 10 + (s[i] - '0');
		i++;
	}
	return (sign * res);
}

void ft_para_init(char **av, t_philo *philo)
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
void	data_init(t_philo *philo, char **av, pthread_mutex_t *forks)
{
	int	i;
	
	i = 0;
	while (i < ft_atoi(av[1]))
	{
		philo[i].phi_id = i + 1;
		philo[i].eating = 0;
		philo[i].meal_nbr = 0;
		ft_para_init(av, philo);
		philo[i].start_time = ft_gettime();
		philo[i].last_meal_time = ft_gettime();
		philo[i].l_fork = &forks[i];
		if (i == 0)
			philo[i].r_fork = &forks[philo[i].phi_nbr - 1];
		else
			philo[i].r_fork = &forks[i - 1];
		i++;
	}
}

// void	lock_init(t_philo *philo, pthread_mutex_t *forks,
// 		char **av)
// {
// 	int i;

// 	while (i < ft_atoi(av[1]))
// 	{
// 		philo[phi_pos].l_fork = &forks[phi_pos];
// 		philo[phi_pos].r_fork = &forks[(phi_pos + 1) % philo->phi_nbr];
// 		phi_pos++;
// 	}
// 	i = 0;
// 	while (i < philo->phi_nbr)
// 	{
// 		pthread_mutex_init(philo[i].l_fork, NULL);
// 		pthread_mutex_init(philo[i].r_fork, NULL);
// 		philo[i].dead_mtx = dead_mtx;
// 		i++;
// 	}
// 	pthread_mutex_init(philo->dead_mtx, NULL);
// }

void lock_init(int phi_nbr, pthread_mutex_t *forks, t_data *data, t_philo *philo)
{
	int i;
	//int	*dead_flag;

	i = 0;
	while (i < phi_nbr)
	{
		pthread_mutex_init(&forks[i], NULL);
		i++;
	}
	//dead_flag = malloc_safe(sizeof(int));
	//*dead_flag = 0;
	data->philo = philo;
	data->dead_flag= 0;
	pthread_mutex_init(&data->dead_mtx, NULL);
	pthread_mutex_init(&data->print_mtx, NULL);
 	pthread_mutex_init(&data->meal_mtx, NULL);
}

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