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


void *coder_routine(void *arg)
{
    t_data *data = arg;
  

    pthread_mutex_lock(data->dongles);
    log_state(data,"has taken the left dongle\n");
    log_state(data,"has taken the right dongle\n");
    log_state(data,"started compiling\n");
    usleep(data->time_to_compile * 1000);
    log_state(data,"finished compiling\n");
    usleep(data->dongle_cooldown * 1000);
    pthread_mutex_unlock(data->dongles);
    usleep(data->dongle_cooldown * 1000);
    log_state(data, "started debugging\n");
    usleep(data->time_to_debug * 1000);
    log_state(data,"is refactoring\n");
    usleep(data->time_to_refactor * 1000);

    return (NULL);
}


int num_of_coders(int num_of_coders)
{
    int i;
    int status;
    t_data  *data;
    pthread_t   thread[num_of_coders];

    i = 0;
    while (i <= num_of_coders)
    {
        status = pthread_create(&thread[i], NULL, &coder_routine, &data[i]);
        if (!status) return (-1);

        i++;
    }

    i = 0;
    while (i <= num_of_coders)
    {
        pthread_join(thread[i], NULL);
        i++;
    }
    return 0;
}


int main(void)
{
    int i;
    int status;
    long simulation_time;
    pthread_mutex_t dongles[4];
    pthread_mutex_t log_mutex;
    pthread_t thread[4];
    t_data data[4];

    i = 0;
    pthread_mutex_init(&log_mutex, NULL);
    simulation_time = get_time_in_ms();
    while (i < 4)
    {
        pthread_mutex_init(&dongles[i], NULL);
        data[i].time_to_compile = 1000;
        data[i].time_to_debug = 2000;
        data[i].time_to_refactor = 3000;
        data[i].dongle_cooldown = 5000;
        data[i].coder = i + 1;
        data[i].simulation_time = simulation_time;
        data[i].id = i + 1;
        data[i].dongles = &dongles[i];
        data[i].log_mutex = &log_mutex;
        status = pthread_create(&thread[i], NULL, &coder_routine, &data[i]);
        if (status != 0)
            return -1;
        i++;
    }

    i = 0;
    while (i < 4)
    {
        pthread_join(thread[i],NULL);
        pthread_mutex_destroy(&dongles[i]);
        i++;
    }

    pthread_mutex_destroy(&log_mutex);

    return 0;
}