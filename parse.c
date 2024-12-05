/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 20:45:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/05 11:27:11 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * check '-'
 * check 'legit': space, symbol etc
 * check int_max: if len > 10,
 */
static char	*ft_check_input(const char *s)
{
	size_t	len;
	char	*result;

	len = 0;
	while ((*s >= 9 && *s <= 13) || *s == ' ')
		s++;
	if (*s == '+' || *s == '-')
	{
		if (*s == '+')
			s++;
		else if (*s == '-')
			ft_error("Negative Input is Invalid.\n"); // todo: ft_error
	}
	result = s;
	while (*s)
	{
		if (!(*s >= '0' && *s <= '9'))
			ft_error("Non Numerical Input include.\n");
		s++;
	}
	return (result);
}

static long	ft_atol(char *s)
{
	char	*nbr;
	long	res;

	nbr = ft_check_input(s);
	res = 0;
	while (*nbr >= '0' && *nbr <= '9')
		res = res * 10 + (nbr++ - '0');
	if (res > 2147483647) //int max
		ft_error("Input is too big.\n");
	return (res);
}

/**
 * @para: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 * usleep: use millisecd
 * 1 second = 1,000 ms (milliseconds)
 * 1 ms = 1,000 us (microseconds)
 */
void	parse_input(t_data *data, char **av)
{
	data->phi_nbr = ft_atol(av[1]);
	data->time_die = ft_atol(av[2]) * (pow(10, 3));
	data->time_eat = ft_atol(av[3]) * (pow(10, 3));
	data->time_sleep = ft_atol(av[4]) * (pow(10, 3));
	if (av[5])
		data->min_meal = ft_atol(av[5]);
	// check 60ms bench (why?)
}
