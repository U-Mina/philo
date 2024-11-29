POSIX thread

int	pthread_create(pthread_t *thread, ): 
		* create the id of thread
		* script
			+ optional
			+ thread_wait
		* -joinable (flag
			+ joinable thread
		* -preserved (flag

pthread_detach
	: mark a thread for deletion
pthread_join
	: causes the calling thread to wait for the termination of the specified thread 
		- in another words, wait for a thread to finish execution
		- int pthread_join(pthread_t thread, void **return_val)
mutex:
	mutual exclusion. 
	防止多个thread同时访问共享资源/空间/code
	为了保证thread safety, ONE thread at one given time
pthread_mutex_init
	: init a mutex with specified attribute
pthread_mutex_destroy
	: destroy a mutex
pthread_mutex_lock
	: lock a mutex and block until it becomes available
pthread_mutex_unlock
	:unlock

avoid: deadlock, race