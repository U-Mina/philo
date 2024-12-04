/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:54:39 by ewu               #+#    #+#             */
/*   Updated: 2024/12/03 21:08:54 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
int main(int ac, char **av)
{
	t_data data;

	if (correct num of para 5 || 6)
		//do smth
		(1) ft_parse input (str to nbr?)
			+ ft_atol(chat *s)
			+ check int min/max
			+ timestamp;
		(2) data init
		(3) execution
		(4) clean
	else if
		ft_error_exit;
}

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
	
}