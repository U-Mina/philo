/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behaviour.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 16:16:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 12:31:12 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */
void ft_print_behav(t_philo *philo, t_behav behav)
{
	long tm_pass;

	tm_pass = ft_gettime(MS) - philo->data->start_time;
	mtx_action(philo->data->behav_mtx, LOCK);
	if (!ft_finish(philo->data))
	{
		if (behav == TAKE_F)
			printf("%ld" "Philo No. %ld takes a fork.\n", tm_pass, philo->id_phi);
		else if (behav == EAT)
			printf("%ld" "Philo No. %ld is eating.\n", tm_pass, philo->id_phi);
		else if (behav == SLEEP)
			printf("%ld" "Philo No. %ld is sleeping.\n", tm_pass, philo->id_phi);
		else if (behav == THINK)
			printf("%ld" "Philo No. %ld is thinking.\n", tm_pass, philo->id_phi);
		else if (behav == DIED)
			printf("%ld" "Philo No. %ld died.\n", tm_pass, philo->id_phi);
	}
	mtx_action(philo->data->behav_mtx, UNLOCK);
}


void	ft_think(t_philo *philo)
{
	ft_print_behav(philo, THINK);
}
