/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 16:41:13 by ewu               #+#    #+#             */
/*   Updated: 2024/11/29 19:44:14 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int mails = 0;
pthread_mutex_t mutex;

void	*testft()
{
	for (int i = 0; i < 1000000; i++)
	{
		pthread_mutex_lock(&mutex);
		mails++;
		pthread_mutex_unlock(&mutex);
	}
	return NULL;
}

int	main(int ac, char *av[])
{
	pthread_t	p1, p2;
	pthread_mutex_init(&mutex, NULL);

	// create a struct/a var where you can store data/info
	if (pthread_create(&p1, NULL, (void*)testft, NULL) != 0)
		return 1;
	pthread_create(&p2, NULL, (void*)testft, NULL);
	// 1st para: ptr to P1 var
	// 2nd para: NULL make it default
	// 3rd: the function it gonna exe,
	//so we pass 'testft' (fuction is passed as "&)
	// 4th: the argument for the ft we passed
	pthread_join(p1, NULL);
	pthread_join(p2, NULL);

	pthread_mutex_destroy(&mutex);
	printf("the value is: %d\n", mails);
	return 0;
}
