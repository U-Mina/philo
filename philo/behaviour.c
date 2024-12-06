/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behaviour.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 16:16:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/06 17:24:57 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */

void ft_print_behav(t_philo *philo, int BEHAV)
{
	long tm_pass;

	tm_pass = timestamp(MS) - philo->data->start_time;
	mtx_action(philo->data->behav_mtx, LOCK);
	if (BEHAV == TAKE_F && !ft_finish(philo->data))
		printf("%lld" "Philo No. %d takes a fork.\n", tm_pass, philo->id_phi);
	else if (BEHAV == EAT && !ft_finish(philo->data))
		printf("%lld" "Philo No. %d is eating.\n", tm_pass, philo->id_phi);
	else if (BEHAV == SLEEP && !ft_finish(philo->data))
		printf("%lld" "Philo No. %d is sleeping.\n", tm_pass, philo->id_phi);
	else if (BEHAV == THINK && !ft_finish(philo->data))
		printf("%lld" "Philo No. %d is thinking.\n", tm_pass, philo->id_phi);
	else if (BEHAV == DIED && !ft_finish(philo->data))
		printf("%lld" "Philo No. %d died.\n", tm_pass, philo->id_phi);
	mtx_action(philo->data->behav_mtx, UNLOCK);
}

void	ft_thread_monitor(void);
	/**
		* (1) take fork (ch left&right to 1st & 2nd)
		* (2) eat: write eat, update last_meal_time, update nbr_meals, bool FULL
		* (3) release fork
		*/

static void ft_eat(t_philo *philo)
{
	safe_mutex();
	write_status();
	safe_mutex(); // 2nd fork
	write_status();
	//
}

static void	ft_think(t_philo *philo)
{
}