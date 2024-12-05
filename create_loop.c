#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>


//# TOPIC create detach thread'

int main(int ac, char *av[])
{
	pthread_t th[6];
	pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
	pthread_attr_t detached_th;
	// using pthread_attr_t() is bc the thread might finish execution 
	// in between calling pthread_detach and pthread_create
	// so we set set the arrtribute as 'detached' firstly

	pthread_attr_init(&detached_th);
	pthread_attr_setdetachstate(&detached_th, PTHREAD_CREATE_DETACHED);

	pthread_attr_destroy(&detached_th);


}


int odd[8] = { 1, 3, 5, 7, 9, 13, 17, 19};

void* routine(void* arg)
{
	int index = *(int*)arg;//casting to int PTR
	printf("%d\t", odd[index]);
	// free(arg);
	return NULL;
}

/**
 * if use pthread_detach(), can use pthread_exit(0) instaed of return(0)
 * hence, it'll go back *routine ft finish executing
 * then we dont worry about the main thread stop before all other threads, and
 * kill other threads
 */
int main(int ac, char *av[])
{
	pthread_t th[8];
	int i;

	for (i = 0; i<8; i++)
	{
		// int* a = malloc(sizeof(int));
		// *a = i;
		if (pthread_create(&th[i], NULL, &routine, odd + i) != 0)
		{
			perror("fail to create thread");
		}	
		// printf("%d thread is working\n", i);
		pthread_detach(th[i]);
		// once a  thread is detached, it is not joinable
	}

	for (i = 0; i < 8; i++)
	{
		if (pthread_join(th[i], NULL) != 0)
		{
			perror("fail to join");
		}
		// printf("%d thread finished\n", i);
	}
}

#

// pthread_mutex_t mutex;
// int mails = 0;

// void	*testft()
// {
// 	for (int i = 0; i < 1000000; i++)
// 	{
// 		pthread_mutex_lock(&mutex);
// 		mails++;
// 		pthread_mutex_unlock(&mutex);
// 	}
// 	return NULL;
// }

// int	main(int ac, char *av[])
// {
// 	int i = 0;
// 	pthread_t	thd[4];
// 	pthread_mutex_init(&mutex, NULL);

// 	while (i < 4)
// 	{
// 		if (pthread_create(thd + i, NULL, &testft, NULL) != 0)
// 			return 1;
// 		printf("thd %d created\n", i);
// 		i++;
// 	}
// 	// pthread_create(, NULL, (void*)testft, NULL);
// 	for (i = 0; i < 4; i++)
// 	{
// 		if (pthread_join(*(thd + i), NULL) != 0)
// 			return (2);
// 		printf("thd %d finished\n", i);

// 	}
// 	// pthread_join(p2, NULL);

// 	pthread_mutex_destroy(&mutex);
// 	printf("the value is: %d\n", mails);
// 	return 0;
// }
