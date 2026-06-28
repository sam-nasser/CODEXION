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


int get_stop(t_data *data)
{
    int i;

    i = 0;
    while (i <= data->number_of_compiles_required)
        i++;
    
    pthread_mutex_lock(data->stop_mutex);
    return (data->stop_simulation);
    pthread_mutex_unlock(data->stop_mutex);

}


void set_stop(t_data *data, int value)
{
    if (burnout_detector(data) == 1 && value == data->number_of_compiles_required)
    {
        pthread_mutex_lock(data->stop_mutex);
        value = data->stop_simulation = 1;
        pthread_mutex_unlock(data->stop_mutex);
    }
}


int burnout_detector(t_data *data)
{
    int temp;
    int previous_compile;
    int latest_compile;
    int i;

    latest_compile = data->time_to_compile;

    i = 0;
    while (i <= data->number_of_compiles_required)
    {
        temp = latest_compile;
        latest_compile = previous_compile;
        previous_compile = temp;

        if (latest_compile > data->time_to_burnout)
        {
            printf("Coder ID %d has burned out", data->id);
            data->stop_simulation = 1;
            return (1);
        }
        i++;
    }
    return (0);
}



// time_to_compile 150 ms
// time_to_burnout 600 ms