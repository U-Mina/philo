/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 15:16:59 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 16:33:21 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void ft_print_behav(t_philo *philo, int id, char *s)
{
	size_t tm;
	
	pthread_mutex_lock(philo->print_mtx);
	tm = ft_gettime() - philo->start_time;
	if (!ft_finish(philo))
		printf("%d %d %s", tm, id, s);
	pthread_mutex_unlock(philo->print_mtx);
}

int ft_finish(t_philo *philo)
{
	pthread_mutex_lock(philo->dead_mtx);
	if (*philo->dead == 1)
	{
		pthread_mutex_unlock(philo->dead_mtx);
		return (1);
	}
	pthread_mutex_unlock(philo->dead_mtx);
	return (0);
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
	pthread_mutex_destroy(&data->meal_mtx);
	pthread_mutex_destroy(&data->print_mtx);
	while (i < data->philo[0].phi_nbr)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;	
	}
	// free(data->philo);
	// free(data);
}
