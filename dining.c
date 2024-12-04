/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dining.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 22:35:42 by ewu               #+#    #+#             */
/*   Updated: 2024/12/04 16:42:25 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// (1) no meal, return
// (2) if only 1 PHILO - seperate care
// (3) create all threads/philo 
// 	- a monitor thread (searc for death)
// 	- sychronization -> simutaneously 
// (4) pthread_join (wait)

void start_dinner(t_data *input)
{
	int i = 0;
	
	if (input->n_of_meal == 0)
		return ;
	else if (input->n_of_phi == 1)
		//todo extra ft
	else
	{
		//create all thread, call enum: safe_pthread ft
		int i = 0;
		while (i++ < input->n_of_phi)
			ft_safe_thread(&input->philo[i].id, ft_dining, &input->philo[i], CREATE);
	}
	
}

/**
 * (1) wait all thread, synchronoize
 * (2) endless loop
 */
void *ft_dining(void *data)
{
	t_philo *philo;
	
	philo = (t_philo *)data;
	sychronize() // syschro thread
}