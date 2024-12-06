/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timestamp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 18:24:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/06 16:59:17 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long timestamp(long TIME)
{
	struct timeval t_val;
	if (gettimeofday(&t_val, NULL) != 0)
		ft_error("gettimeofday fail");
	if (TIME == MS)
		return (t_val.tv_sec * (pow(10, 3)) + t_val.tv_usec / (pow(10, 3)));
	else if (TIME == US)
		return (t_val.tv_sec * (pow(10, 6)) + t_val.tv_usec);
	else
		ft_error("invalid time input");
}

// accurate usleep
void ft_usleep(long tm, t_data *data)
{
	long start;
	long tm_pass;
	long tm_left;
	
	start = timestamp(US);
	while (timestamp(US) - start < tm)
	{
		if (ft_finish(data))
			break ;
		// tm_pass = timestamp(US) - start;
		// tm_left = tm - tm_pass;
		// if (tm_left < 1000)
		// 	usleep (tm/2);
		else
		{
			while (timestamp(US) - start < tm)
				;
		}
	}
}
