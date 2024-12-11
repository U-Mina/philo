/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 15:16:59 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 14:44:16 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void ft_print_behav(t_philo *philo, int id, char *s)
{
	size_t tm;
	
	pthread_mutex_lock(philo->dead_mtx);
	tm = ft_gettime() - philo->start_time;
	if (!ft_dead(philo))
		printf("%zu %d %s", tm, id, s);
	pthread_mutex_unlock(philo->dead_mtx);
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

void ft_clean(t_philo *philo, pthread_mutex_t *forks, pthread_mutex_t *dead_mtx)
{
	int i;

	i = 0;
	while (i++ < philo->phi_nbr)
	{
		pthread_mutex_destroy(philo[i].l_fork);
		pthread_mutex_destroy(philo[i].r_fork);
		// pthread_mutex_destroy(&forks[i]);
	}
	pthread_mutex_destroy(philo->dead_mtx);
	pthread_mutex_destroy(forks);
	// pthread_mutex_destroy(&data->meal_mtx);
	// pthread_mutex_destroy(&data->print_mtx);
	// while (i < data->philo[0].phi_nbr)
	// {
	// 	i++;	
	// }
	free(philo->dead_flg);
	free(forks);
	free(dead_mtx); // or add another var: dead
	free(philo);
}
