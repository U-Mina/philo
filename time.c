/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 18:24:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 07:57:29 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t ft_gettime()
{
	struct timeval time;
	if (gettimeofday(&time, NULL) != 0)
		ft_error("gettimeofday fail");
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));

}

void ft_usleep(size_t tm)
{
	size_t start;
	
	start = ft_gettime();
	while (ft_gettime() - start < tm)
	{
		usleep(500);
	}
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