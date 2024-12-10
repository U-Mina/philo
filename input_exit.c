/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 20:45:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 07:36:41 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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

bool	ft_check_input(char *s)
{
	int i;

	i = 0;
	while (s[i] != 0)
	{
		if (s[i] < '0' || s[i] > '9')
			return (false);
		i++;
	}
	return (true);
}

void ft_error(char *s)
{
	printf("%s", s);
	exit(EXIT_FAILURE);
}

//todo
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

/**
 * check '-'
 * check 'legit': space, symbol etc
 * check int_max: if len > 10,
 */
// char	*ft_check_input(char *s)
// {
// 	size_t	len;
// 	char	*result;

// 	len = 0;
// 	while ((*s >= 9 && *s <= 13) || *s == ' ')
// 		s++;
// 	if (*s == '+' || *s == '-')
// 	{
// 		if (*s == '+')
// 			s++;
// 		else if (*s == '-')
// 			ft_error("Negative Input is Invalid.\n");
// 	}
// 	result = s;
// 	while (*s)
// 	{
// 		if (!(*s >= '0' && *s <= '9'))
// 			ft_error("Non Numerical Input include.\n");
// 		s++;
// 	}
// 	return (result);
// }
	// char	*nbr;
	// long	res;

	// nbr = ft_check_input(s);
	// while (*nbr >= '0' && *nbr <= '9')
	// 	res = res * 10 + (*(nbr++) - '0');
	// if (res > 2147483647)
	// 	ft_error("Input is too big.\n");
	// return (res);
