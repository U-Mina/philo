/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timestamp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 18:24:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 20:25:13 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t ft_gettime(t_time tm)
{
	struct timeval t_val;
	if (gettimeofday(&t_val, NULL) != 0)
		ft_error("gettimeofday fail");
	if (tm == MS)
		return ((t_val.tv_sec * 1000) + (t_val.tv_usec / 1000));
	else if (tm == US)
		return ((t_val.tv_sec * 1000000) + t_val.tv_usec);
	else
		ft_error("invalid time input");
	return (2);
}

// accurate usleep
void ft_usleep(long tm, t_philo *philo)
{
	long start;
	// long tm_pass;
	// long tm_left;
	
	start = ft_gettime(US);
	while (ft_gettime(US) - start < tm)
	{
		if (ft_finish(philo))
			break ;
		// tm_pass = timestamp(US) - start;
		// tm_left = tm - tm_pass;
		// if (tm_left < 1000)
		// 	usleep (tm/2);
		else
		{
			while (ft_gettime(US) - start < tm)
				;
		}
	}
}
