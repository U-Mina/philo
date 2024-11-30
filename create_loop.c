#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

pthread_mutex_t mutex;
int mails = 0;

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
	int i = 0;
	pthread_t	thd[4];
	pthread_mutex_init(&mutex, NULL);

	while (i < 4)
	{
		if (pthread_create(thd + i, NULL, &testft, NULL) != 0)
			return 1;
		printf("thd %d created\n", i);
		i++;
	}
	// pthread_create(, NULL, (void*)testft, NULL);
	for (i = 0; i < 4; i++)
	{
		if (pthread_join(*(thd + i), NULL) != 0)
			return (2);
		printf("thd %d finished\n", i);

	}
	// pthread_join(p2, NULL);

	pthread_mutex_destroy(&mutex);
	printf("the value is: %d\n", mails);
	return 0;
}