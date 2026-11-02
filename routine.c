#include "codexion.h"


long get_time_in_ms(void)
{
    struct timeval tv;
    long seconds;
    long milliseconds, microseconds;

    if (gettimeofday(&tv, NULL) != 0)
        return 1;
    seconds = tv.tv_sec;
    microseconds = tv.tv_usec;
    milliseconds = seconds * 1000 + microseconds / 1000;

    return (milliseconds);
}


int take_dongle(t_dongle *dongle, t_data *data)
{
	t_queue *queue;

	queue = dongle->queue;
	
	pthread_mutex_lock(dongle->lock);
	enqueue(queue,data->id);
	printf("Coder id %d joins the waiting queue.\n",data->id);
	while (dongle->stopping == 0 && (dongle->available == 0 || queue->queue[0] != data->id))
	{
		pthread_cond_wait(dongle->state, dongle->lock);
	}
	if (get_stop(data) == 1)
	{
		remove_from_queue(queue, data->id);
    	pthread_cond_broadcast(dongle->state);
		pthread_mutex_unlock(dongle->lock);
		return (1);
	}

	dequeue(queue);
	printf("Coder id %d exits the queue\n",data->id);
	dongle->available = 0;
		
	pthread_mutex_unlock(dongle->lock);
	return (0);
}


int release_dongle(t_dongle *dongle)
{
	pthread_mutex_lock(dongle->lock);
	if (dongle->available == 0)
	{
		dongle->available = 1;
		pthread_cond_broadcast(dongle->state);
		pthread_mutex_unlock(dongle->lock);
	}
	else
		pthread_mutex_unlock(dongle->lock);

	return (0);
}


int coder_routine(t_data *data)
{
	if (data->id % 2 != 0)
	{
		if (take_dongle(data->left_dongle, data) != 0)
			return (1);

		log_state(data, "has taken the left dongle\n");
		if (take_dongle(data->right_dongle, data) != 0)
		{
			release_dongle(data->left_dongle);
			return (1);
		}
		log_state(data, "has taken the right dongle\n");
	}
	else
	{
		if (take_dongle(data->right_dongle, data) != 0)
		{
			release_dongle(data->right_dongle);
			return (1);
		}
		log_state(data, "has taken the left dongle\n");
	}
	return (0);
}


void *compiling(void *arg) 
{
	t_data *data;
       
	data = arg;
	while (get_stop(data) != 1 && coder_routine(data) == 0) 
	{
		set_last_compile(data);
		log_state(data,"started compiling\n"); 
		usleep(data->time_to_compile * 1000); 
		log_state(data,"finished compiling\n"); 
		release_dongle(data->left_dongle);
		release_dongle(data->right_dongle);
		
		log_state(data,"started debugging\n");
		usleep(data->time_to_debug * 1000);
		log_state(data,"started refactoring\n");
		usleep(data->time_to_refactor * 1000);	

		if (coder_routine(data) != 0)
			return (NULL);

		pthread_mutex_lock(data->compile);
		data->compile_count++; 
		pthread_mutex_unlock(data->compile);
		// printf("\n$$ *** Compile count no. %d *** $$\n",data->compile_count);
	} 
	return (NULL);
}
