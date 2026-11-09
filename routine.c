#include "codexion.h"


int	take_dongle(t_dongle *dongle, t_data *data)
{
	int	stopped;

	pthread_mutex_lock(dongle->lock);
	if (dongle->stopping || get_stop(data))
	{
		pthread_mutex_unlock(dongle->lock);
		return (1);
	}
	enqueue(dongle->queue, data->id,get_deadline(data), data->scheduler);
	pthread_cond_broadcast(dongle->state);
	stopped = finish_dongle_wait(dongle, data);
	pthread_mutex_unlock(dongle->lock);
	return (stopped);
}


int release_dongle(t_dongle *dongle, t_data *data)
{
    pthread_mutex_lock(dongle->lock);
    dongle->cooldown_until = get_time_in_ms()
        + data->dongle_cooldown;
    dongle->available = 1;
    pthread_cond_broadcast(dongle->state);
    pthread_mutex_unlock(dongle->lock);
    return (0);
}


int	finish_dongle_wait(t_dongle *dongle, t_data *data)
{
	int	stopped;

	stopped = wait_for_dongle(dongle, data);
	if (stopped)
		remove_from_queue(dongle->queue, data->id, data->scheduler);
	else
	{
		dequeue(dongle->queue, data->scheduler);
		dongle->available = 0;
	}
	pthread_cond_broadcast(dongle->state);
	return (stopped);
}


int	take_left_first(t_data *data)
{
	if (take_dongle(data->left_dongle, data))
		return (1);
	log_state(data, "has taken the left dongle\n");
	if (take_dongle(data->right_dongle, data))
	{
		release_dongle(data->left_dongle, data);
		return (1);
	}
	log_state(data, "has taken the right dongle\n");
	return (0);
}

int	take_right_first(t_data *data)
{
	if (take_dongle(data->right_dongle, data))
		return (1);
	log_state(data, "has taken the right dongle\n");
	if (take_dongle(data->left_dongle, data))
	{
		release_dongle(data->right_dongle, data);
		return (1);
	}
	log_state(data, "has taken the left dongle\n");
	return (0);
}


int	coder_routine(t_data *data)
{
	if (data->number_of_coders == 1)
		return (single_coder(data));
	if (data->id % 2)
		return (take_left_first(data));
	return (take_right_first(data));
}


void	compile_code(t_data *data)
{
	set_last_compile(data);
	log_state(data, "started compiling\n");
	usleep(data->time_to_compile * 1000);
	log_state(data, "finished compiling\n");
	pthread_mutex_lock(data->compile);
	data->compile_count++;
	pthread_mutex_unlock(data->compile);
	release_dongle(data->left_dongle, data);
	release_dongle(data->right_dongle, data);
}


void	*compiling(void *arg)
{
	t_data	*data;

	data = arg;
	while (get_stop(data) != 1 && coder_routine(data) == 0)
	{
		compile_code(data);
		log_state(data, "started debugging\n");
		interruptible_sleep(data, data->time_to_debug);
		log_state(data, "started refactoring\n");
		interruptible_sleep(data, data->time_to_refactor);
	}
	return (NULL);
}


int	single_coder(t_data *data)
{
	if (take_dongle(data->left_dongle, data))
		return (1);
	log_state(data, "has taken a dongle\n");
	while (!get_stop(data))
		usleep(1000);
	release_dongle(data->left_dongle, data);
	return (1);
}