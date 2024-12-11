/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 18:24:08 by ewu               #+#    #+#             */
/*   Updated: 2024/12/11 15:27:04 by ewu              ###   ########.fr       */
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

int ft_usleep(t_philo *philo, size_t tm)
{
	size_t start;
	
	start = ft_gettime();
	while (ft_gettime() - start < tm)
	{
		if (ft_dead(philo))
			return (1);
		usleep(10);
	}
	return (0);
}
