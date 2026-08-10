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

// for one programmer
void *coder_routine(void *arg)
{
    t_data *data = arg;
    
    while ((data->start_time <= data->stop_time))
    {   
        if (data->id % 2 != 0)
        {
            pthread_mutex_lock(data->left_dongle);
            log_state(data,"has taken the left dongle\n");
            pthread_mutex_lock(data->right_dongle);
            log_state(data,"has taken the right dongle\n");
        }
        else
        {
            pthread_mutex_lock(data->right_dongle);
            log_state(data,"has taken the right dongle\n");
            pthread_mutex_lock(data->left_dongle);
            log_state(data,"has taken the left dongle\n");
        }
        log_state(data,"started compiling\n");
        set_last_compile(data);
        usleep(data->time_to_compile * 1000);
        log_state(data,"finished compiling\n");
        pthread_mutex_unlock(data->left_dongle);
        pthread_mutex_unlock(data->right_dongle);
        usleep(data->dongle_cooldown * 1000);
        log_state(data, "started debugging\n");
        usleep(data->time_to_debug * 1000);
        log_state(data,"is refactoring\n");
        usleep(data->time_to_refactor * 1000);
        data->start_time++;
        data->compile_count++;
    }

    printf("%d",data->start_time);
    return (NULL);
}


int main(void)
{
    int i;
    int status, mon, comp;
    long simulation_time;
    pthread_mutex_t dongles[4];
    pthread_mutex_t log_mutex;
    pthread_mutex_t state_mutex;
    pthread_mutex_t stop_mutex;
    pthread_mutex_t compile;
    pthread_t thread[4];
    pthread_t moni;
    pthread_t compi;
    t_data data[5];

    i = 0;
    pthread_mutex_init(&compile,NULL);
    pthread_mutex_init(&stop_mutex, NULL);
    pthread_mutex_init(&log_mutex, NULL);
    pthread_mutex_init(&state_mutex, NULL);
    simulation_time = get_time_in_ms();
    while (i < 4)
    {
        pthread_mutex_init(&dongles[i], NULL);
        data[i].time_to_compile = 1000;
        data[i].time_to_debug = 2000;
        data[i].time_to_refactor = 3000;
        data[i].dongle_cooldown = 5000;
        data[i].coder = i;
        data[i].simulation_time = simulation_time;
        data[i].id = i + 1;
        data[i].left_dongle = &dongles[i];
        data[i].right_dongle = &dongles[(i + 1) % 4];
        data[i].log_mutex = &log_mutex;
        data[i].state_mutex = &state_mutex;
        data[i].stop_mutex = &stop_mutex;
        data[i].start_time = 0;
        data[i].stop_time = 5;
        data[i].number_of_compiles_required = 1;
        data[i].last_compile_start = simulation_time;
        data[i].stop_simulation = 0;
        data[i].time_to_burnout = 10000;
        data[i].compile_count = 0;
        status = pthread_create(&thread[i], NULL, &coder_routine, &data[i]);
        if (status != 0)
            return -1;
        
        i++;
    }
    mon = pthread_create(&moni,NULL,&monitor_routine,data);
    if (mon != 0)
        return -1;
    else
        pthread_join(moni,NULL);

    
    comp = pthread_create(&compi, NULL, &num_of_compiles, data);
    if (comp != 0)
        return -1;
    else
        pthread_join(compi,NULL);

    i = 0;
    while (i < 4)
    {
        pthread_join(thread[i],NULL);
        pthread_mutex_destroy(&dongles[i]);
        i++;
    }

    pthread_mutex_destroy(&compile);
    pthread_mutex_destroy(&log_mutex);
    pthread_mutex_destroy(&state_mutex);
    pthread_mutex_destroy(&stop_mutex);

    return 0;
}
