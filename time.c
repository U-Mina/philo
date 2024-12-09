/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 18:24:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 21:18:44 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t ft_gettime(t_time tm)
{
	struct timeval time;
	if (gettimeofday(&time, NULL) != 0)
		ft_error("gettimeofday fail");
	if (tm == MS)
		return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
	else if (tm == US)
		return ((time.tv_sec * 1000000) + time.tv_usec);
	else
		ft_error("invalid time input");
	return (2);
}
/**
// accurate usleep
	// tm_pass = timestamp(US) - start;
	// tm_left = tm - tm_pass;
	// if (tm_left < 1000)
	// 	usleep (tm/2);
	else
	{
		while (ft_gettime(US) - start < tm)
			;
	}
*/
void ft_usleep(size_t tm, t_philo *philo)
{
	size_t start;
	
	start = ft_gettime(MS);
	while (ft_gettime(MS) - start < tm)
	{
		if (ft_finish(philo))
			break ;
		else
			usleep(500);
	}
	return (0);
}

