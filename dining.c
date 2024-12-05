/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dining.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 22:35:42 by ewu               #+#    #+#             */
/*   Updated: 2024/12/04 20:24:20 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// (1) no meal, return
// (2) if only 1 PHILO - seperate care
// (3) create all threads/philo 
// 	- a monitor thread (searc for death)
// 	- sychronization -> simutaneously 
// (4) pthread_join (wait)

/**
 * monitor: constantly check dead philo
 */

void ft_monitor()

void start_dinner(t_data *input)
{
	int i = 0;
	
	if (input->n_of_meal == 0)
		return ;
	else if (input->n_of_phi == 1)
		//todo extra
		ft_one_philo();
	else
	{
		//create all thread, call enum: safe_pthread ft
		int i = 0;
		while (i++ < input->n_of_phi)
			ft_safe_thread(&input->philo[i].id, ft_dining, &input->philo[i], CREATE);
	}
	//start dinner
	input->start_time = timestamp(MS);
	
	//thread are ready, set the bool 'all thread ready' to true
	set_bool(&input->mtx, &input->synch, true);
	
	//wait for synch
	i = 0;
	while (i++ < input->n_of_phi)
		safe_thread(&input->philo[i].id, NULL, NULL, JOIN);
	
	
}

/**
 * (1) wait all thread, synchronoize
 * (2) endless loop
 */
void *ft_dining(void *data)
{
	t_philo *philo;
	
	philo = (t_philo *)data;
	sychro(); // syschro thread
	
	while (!simulation_finished(philo->input))
	{
		//check: (1) full? --> break ;
		if (philo->full)
			break ;
		// (2) eat
		ft_eat(philo);
		// (3) sleep
		ft_sleep(philo); 
		// (4) think
		ft_think(philo);
	}
}

/**
 * (1) take fork (ch left&right to 1st & 2nd)
 * (2) eat: write eat, update last_meal_time, update nbr_meals, bool FULL
 * (3) release fork
 */
static void ft_eat(t_philo *philo)
{
	safe_mutex();
	write_status();
	safe_mutex(); //2nd fork
	write_status();

	//
}

static void ft_think(t_philo *philo)
{
	
}