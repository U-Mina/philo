/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behaviour.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 16:16:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 20:40:58 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
// mtx_action(philo->data->behav_mtx, LOCK);
// if (!ft_finish(philo->data))
// {
// 	if (behav == TAKE_F)
// 		printf("%d" "Philo No. %ld takes a fork.\n", tm_pass, philo->id_phi);
// 	else if (behav == EAT)
// 		printf("%ld" "Philo No. %ld is eating.\n", tm_pass, philo->id_phi);
// 	else if (behav == SLEEP)
// 		printf("%ld" "Philo No. %ld is sleeping.\n", tm_pass, philo->id_phi);
// 	else if (behav == THINK)
// 		printf("%ld" "Philo No. %ld is thinking.\n", tm_pass, philo->id_phi);
// 	else if (behav == DIED)
// 		printf("%ld" "Philo No. %ld died.\n", tm_pass, philo->id_phi);
// }
// mtx_action(philo->data->behav_mtx, UNLOCK);
 */
void ft_print_behav(t_philo *philo, t_behav behav)
{
	size_t tm_pass;
	
	mtx_action(philo->print_mtx, LOCK);
	tm_pass = ft_gettime(MS) - philo->start_time;
	if (!ft_finish(philo))
	{
		if (behav == TAKE_F)
		printf("%ld" "Philo No. %d takes a fork.\n", tm_pass, philo->id_phi);
		else if (behav == EAT)
			printf("%ld" "Philo No. %d is eating.\n", tm_pass, philo->id_phi);
		else if (behav == SLEEP)
			printf("%ld" "Philo No. %d is sleeping.\n", tm_pass, philo->id_phi);
		else if (behav == THINK)
			printf("%ld" "Philo No. %d is thinking.\n", tm_pass, philo->id_phi);
		else if (behav == DIED)
			printf("%ld" "Philo No. %d died.\n", tm_pass, philo->id_phi);
	}
	mtx_action(philo->print_mtx, UNLOCK);
}


/**
 * (1) take fork (mtx 2 forks)
 * (2) print, eat, update 'last_meal_time', update 'meal_nbr',
	update bool 'full'
 * (3) release fork
		// mtx_action(&philo->meal_mtx, LOCK);
		// philo->full = true;
		// mtx_action(&philo->meal_mtx, UNLOCK);
 */
void	ft_eat(t_philo *philo)
{
	mtx_action(&philo->r_fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	mtx_action(&philo->l_fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	philo->eating = true;
	ft_print_behav(philo, EAT);
	mtx_action(&philo->meal_mtx, LOCK);
	philo->last_meal_time = ft_gettime(MS);
	philo->meal_nbr++;
	mtx_action(&philo->meal_mtx, UNLOCK);
	ft_usleep(philo->time_eat, philo);
	philo->eating = false;
	
	if (philo->meal_nbr == philo->min_meal) // checked in monitor?
	{
		set_bool(philo->meal_mtx, &philo->full, true);
	}
	mtx_action(&philo->r_fork, UNLOCK);
	mtx_action(&philo->l_fork, UNLOCK);
	// finish eating, release fork
}

/**
 * same with ft_dining, synchr - update last meal - update working thread nbr
 * lock First fork
	mtx_action(philo[0], CREATE);
	ft_check_syn(philo->data);
	set_val(&philo->mtx_phi, &philo->last_meal_time, ft_gettime(MS));
	philo->data->wk_nbr++;
	mtx_action(philo->data->data_mtx, UNLOCK);
	
//mtx_action(&philo->first_fork->fork, LOCK);
 */
void *ft_one_eat(t_philo *philo)
{
	mtx_action(philo->r_fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	ft_usleep(philo->time_die, philo);
	mtx_action(philo->r_fork, UNLOCK);
	return (NULL);
}

void	ft_think(t_philo *philo)
{
	ft_print_behav(philo, THINK);
}

void	ft_sleep(t_philo *philo)
{
	ft_print_behav(philo, SLEEP);
	ft_usleep(philo->time_sleep, philo);
}
