/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setter_getter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 16:53:02 by ewu               #+#    #+#             */
/*   Updated: 2024/12/06 16:25:15 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void set_bool(pthread_mutex_t *mtx, bool *dst, bool flag)
{
	safe_mutex(mtx, LOCK);
	*dst = flag;
	safe_mutex(mtx, UNLOCK);
}

bool get_bool(pthread_mutex_t *mtx, bool *flag)
{
	bool retval;
	
	safe_mutex(mtx, LOCK);
	retval = *flag;
	safe_mutex(mtx, UNLOCK);
	return retval;
}