/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setter_getter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 16:53:02 by ewu               #+#    #+#             */
/*   Updated: 2024/12/07 15:55:11 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void set_bool(pthread_mutex_t *mtx, bool *dst, bool flag)
{
	mtx_action(mtx, LOCK);
	*dst = flag;
	mtx_action(mtx, UNLOCK);
}

bool get_bool(pthread_mutex_t *mtx, bool *val)
{
	bool retval;
	
	mtx_action(mtx, LOCK);
	retval = *val;
	mtx_action(mtx, UNLOCK);
	return retval;
}

bool	ft_finish(t_data *data)
{
	return (get_bool(data->data_mtx, &data->end));
}
