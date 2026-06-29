#include "codexion.h"

void log_state(t_data *data, char *message)
{
    long now = get_time_in_ms();
    int t;

    t = now - data->simulation_time;
    pthread_mutex_lock(data->log_mutex);
    printf("%d Coder %d %s", t, data->id ,message);
    pthread_mutex_unlock(data->log_mutex);
}


long between_compile_time(void)
{
    t_data *data;
    int first;
    int last;
    int temp;
    long time;

    time = get_time_in_ms();
    first = time - data->time_to_burnout;

    temp = first;
    first = last;
    last = temp;
  
    return (last);
}


int get_stop(t_data *data)
{
    int stop;

    pthread_mutex_lock(data->stop_mutex);
    stop = data->stop_simulation;
    pthread_mutex_unlock(data->stop_mutex);
    return (stop);
}


void set_stop(t_data *data, int value)
{
    pthread_mutex_lock(data->stop_mutex);
    data->stop_simulation = value;
    pthread_mutex_unlock(data->stop_mutex);
}


void monitor(t_data *data)
{
    int i;
    int j;
    long burnout;

    i = 0;
    burnout = between_compile_time();
    while (1)
    {
        j = 0;
        while (j <= data->id)
        {
            if (burnout < /* milliseconds */)
            {
                printf("Coder ID %d has burned out.", data->id);            
                set_stop(data->stop_simulation,1);
            }
            j++;
        }
        i++;
    }
}
