/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   behaviour.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 16:16:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/07 15:32:44 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * output @pattern: [tm_us] [phi_id] [behaviour]
 */
void ft_print_behav(t_philo *philo, int BEHAV)
{
	long tm_pass;

	tm_pass = ft_gettime(MS) - philo->data->start_time;
	mtx_action(philo->data->behav_mtx, LOCK);
	if (!ft_finish(philo->data))
	{
		if (BEHAV == TAKE_F)
			printf("%ld" "Philo No. %ld takes a fork.\n", tm_pass, philo->id_phi);
		else if (BEHAV == EAT)
			printf("%ld" "Philo No. %ld is eating.\n", tm_pass, philo->id_phi);
		else if (BEHAV == SLEEP)
			printf("%ld" "Philo No. %ld is sleeping.\n", tm_pass, philo->id_phi);
		else if (BEHAV == THINK)
			printf("%ld" "Philo No. %ld is thinking.\n", tm_pass, philo->id_phi);
		else if (BEHAV == DIED)
			printf("%ld" "Philo No. %ld died.\n", tm_pass, philo->id_phi);
	}
	mtx_action(philo->data->behav_mtx, UNLOCK);
}

/**
 * (1) check all threads running/synchro
 */
void	*ft_monitor(void *val)
{
	int i;
	long check;
	t_data *data;

	i = 0;
	data = (t_data *)val;
	mtx_action(data->data_mtx, LOCK);
	check = data->wk_nbr;
	mtx_action(data->data_mtx, UNLOCK);
	while (!(check == data->phi_nbr)) // mtx needed? //done
		;
	while (!ft_finish(data))
	{
		while (i++ < data->phi_nbr && !ft_finish(data))
		{
			if (ft_starve(data->philo + i))//debug
			{
				set_bool(data->data_mtx, &data->end, true);
				// mtx_action(data->data_mtx, LOCK);
				// data->end = true;
				// mtx_action(data->data_mtx, UNLOCK);
				ft_print_behav(data->philo + i, DIED); 
				//debug '&' or not?
			}
		}
	}
	return (NULL);
}

bool ft_starve(t_philo *philo)
{
	long tm_pass;
	long tm_cur;
	
	if (get_bool(&philo->mtx_phi, &philo->full))
		return (false); // the philo ate min_meal nbr already
	mtx_action(&philo->mtx_phi, LOCK);
	tm_cur = philo->last_meal_time;
	mtx_action(&philo->mtx_phi, UNLOCK); // need to switch order with L-81?
	tm_pass = ft_gettime(MS) - tm_cur / 1000; //tm_cur is US, cvt to MS
	if (tm_pass > (philo->data->time_die / 1000))
		return (true);
	else
		return (false);
}

/**
 * same with ft_dining, synchr - update last meal - update working thread nbr
 * lock First fork
 */
void *ft_one_philo(t_philo *philo)
{
	ft_check_syn(philo->data);
	mtx_action(&philo->mtx_phi, LOCK);
	philo->last_meal_time = ft_gettime(MS);
	mtx_action(&philo->mtx_phi, UNLOCK);
	mtx_action(philo->data->data_mtx, LOCK);
	philo->data->wk_nbr++;
	mtx_action(philo->data->data_mtx, UNLOCK);
	mtx_action(&philo->first_fork->fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	while (!ft_finish(philo->data))
		usleep(100);
	return (NULL);
}
