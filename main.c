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

    pthread_mutex_lock(data->left_dongle);
    log_state(data,"has taken the left dongle\n");
    pthread_mutex_lock(data->right_dongle);
    log_state(data,"has taken the right dongle\n");
    log_state(data,"started compiling\n");
    usleep(data->time_to_compile * 1000);
    log_state(data,"finished compiling\n");
    pthread_mutex_unlock(data->right_dongle);
    pthread_mutex_unlock(data->left_dongle);
    usleep(1000000);
    log_state(data, "started debugging\n");
    usleep(data->time_to_debug * 1000);
    log_state(data,"is refactoring\n");
    usleep(data->time_to_refactor * 1000);

    return (NULL);
}


int main(void)
{
    int i;
    int status;
    long simulation_time;
    pthread_mutex_t left_dongle, right_dongle;
    pthread_mutex_t log_mutex;
    pthread_t thread[4];
    t_data data[4];

    i = 0;
    pthread_mutex_init(&log_mutex, NULL);
    pthread_mutex_init(&left_dongle, NULL);
    pthread_mutex_init(&right_dongle, NULL);
    simulation_time = get_time_in_ms();
    while (i < 4)
    {
        data[i].coder = i + 1;
        data[i].time_to_compile = 1000;
        data[i].time_to_debug = 2000;
        data[i].time_to_refactor = 3000;
        data[i].simulation_time = simulation_time;
        data[i].id = i + 1;
        data[i].log_mutex = &log_mutex;
        data[i].left_dongle = &left_dongle;
        data[i].right_dongle = &right_dongle;
        status = pthread_create(&thread[i], NULL, &coder_routine, &data[i]);
        if (status != 0)
            return -1;
        i++;
    }

    i = 0;
    while (i < 4)
    {
        pthread_join(thread[i],NULL);
        i++;
    }

    pthread_mutex_destroy(&log_mutex);
    pthread_mutex_destroy(&left_dongle);
    pthread_mutex_destroy(&right_dongle);
    return 0;
}