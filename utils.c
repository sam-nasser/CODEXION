#include "codexion.h"

void log_state(t_data *data, char *message)
{
    long now;
    long t;

    pthread_mutex_lock(data->log_mutex);

    if (get_stop(data) == 1)
    {
        pthread_mutex_unlock(data->log_mutex);
        return;
    }

    now = get_time_in_ms();
    t = now - data->simulation_time;

    printf("%ld Coder %d %s", t, data->id, message);

    pthread_mutex_unlock(data->log_mutex);
}


int get_stop(t_data *data)
{
    int stop;

    pthread_mutex_lock(data->stop_mutex);
    stop = *(data->stop_simulation);
    pthread_mutex_unlock(data->stop_mutex);
    return (stop);
}


void set_stop(t_data *data, int value)
{
    pthread_mutex_lock(data->stop_mutex);
    *(data->stop_simulation) = value;
    pthread_mutex_unlock(data->stop_mutex);
}


void set_last_compile(t_data *data)
{
    pthread_mutex_lock(data->state_mutex);
    data->last_compile_start = get_time_in_ms();
    pthread_mutex_unlock(data->state_mutex);
}


void monitor(t_data *data)
{
    int i, programmer;
    long last_compile_time, current_time;
    
    programmer = data->number_of_coders;
    while (get_stop(data) != 1)
    {
        i = 0;
        while (i < programmer)
        {
            current_time = get_time_in_ms();
            pthread_mutex_lock(data[i].state_mutex);
            last_compile_time = data[i].last_compile_start;
            pthread_mutex_unlock(data[i].state_mutex);
            if ((current_time - last_compile_time) > data[i].time_to_burnout)
            {     
                log_state(&data[i],"has burned out.\n"); // this must be highest priority !!
                set_stop(&data[i],1);   
                wake_all_coders(data);
                stop_all_dongles(data);
                return ;  
            }
            i++;
        }
        compiles_required(data);       
        usleep(1000);
    }
}

