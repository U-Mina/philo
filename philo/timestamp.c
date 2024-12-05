/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timestamp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 18:24:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/04 19:11:58 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long timestamp(long TIME)
{
	struct timeval t_val;
	if (gettimeofday(&t_val, NULL) != 0)
		ft_error(); // "gettimeofday fail"
	if (TIME == MS)
		return (t_val.tv_sec * (pow(10, 3)) + t_val.tv_usec / (pow(10, 3)));
	else if (TIME == US)
		return (t_val.tv_sec * (pow(10, 6)) + t_val.tv_usec);
	else
		ft_error("invalid time input");
}

// accurate usleep
void ft_usleep(long usec, t_data *data)
{
	long start_tm;
	
	start_tm = timestamp(US);
	while ()
}