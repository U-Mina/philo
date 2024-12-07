/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:54:39 by ewu               #+#    #+#             */
/*   Updated: 2024/12/07 16:10:17 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
int main(int ac, char **av)
{
	t_data data; // or *data?

	if (ac == 5 || ac == 6)
	{
		parse_input(&data, av);
		ft_init(&data);
		ft_preparation(&data);
		// ft_clean(&data);
	}
	else
		ft_error("Invali input of Parameter.\n");
}

		// //do smth
		// (1) ft_parse input (str to nbr?)
		// 	+ ft_atol(chat *s)
		// 	+ check int min/max
		// 	+ timestamp;
		// (2) data init
		// (3) execution
		// (4) clean