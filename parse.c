/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 20:45:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/03 21:00:04 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static char *check_input(const char *s)
{
	check '-'
	check 'legit': space, symbol etc
	check int_max: if len > 10, 
}

static long ft_atol(char *s)
{
	ft_isspace()//a bool ft, skpi space
	if (*s == '+' || '-') // '-' go to ft_error_exit
	while (isdigit)
		n = n * 10 + (*s++ - '0');
	if (n > int_max)
		ft_error
	return (n); // long
}

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 * usleep: use millisecd
 * 1 second = 1,000 ms (milliseconds)
 * 1 ms = 1,000 us (microseconds)
 */
void parse_input(t_input *input, char **av)
{
	input->n_of_phi = ft_atol(av[1]);
	input->time_die = ft_atol(av[2]) * 1000
	//check 60ms bench (why?)
}