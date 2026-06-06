#include "codexion.h"

long get_time_in_ms(void)
{
    struct timeval tv;
    long seconds;
    long milliseconds;
    long microseconds;

    if (gettimeofday(&tv, NULL) != 0)
        return 1;
    seconds = tv.tv_sec;
    microseconds = tv.tv_usec;
    milliseconds = seconds * 1000 + microseconds / 1000;
    
    return (milliseconds);
}


void *increment(void *arg)
{
    int i = 0;
    t_data *data;
    
    data = arg;
    data->message = "started compiling";
    while (i != 5000000)
    {
        pthread_mutex_lock(data->mutex);
        (*data->counter)++;
        pthread_mutex_unlock(data->mutex);
        i++;
    }
    log_state(data,data->message);

    return (NULL);
}


int main()
{
    int i;
    int id;
    int time;
    int status;
    int counter = 0;
    pthread_t thread[4];
    pthread_mutex_t mutex;
    pthread_mutex_t log_mutex;
    t_data data[4];

    i = 0;
    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&log_mutex, NULL);
    while (i++ < 4)
    {
        data[i].start_time - data[i].simulation_time;
        data[i].id = &id;
        data[i].counter = &counter;
        data[i].log_mutex = &log_mutex;
        data[i].mutex = &mutex;
        data[i].start_time = &time;
        status = pthread_create(&thread[i], NULL, &increment, &data[i]);
        if (status != 0)
            return -1;
        pthread_join(thread[i],NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&log_mutex);

    return 0;
}