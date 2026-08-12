#include "codexion.h"

void *monitor_routine(void *arg)
{
    t_data *data = arg;
    monitor(data);

    return (NULL);
}

void compiles_required(t_data *data)
{
    int count;
    int programmers;
    int j;
    int max;

    j = 0;
    max = 0;
    programmers = data->number_of_coders;
    count = data->number_of_compiles_required;

    while (j < programmers)
    {
        pthread_mutex_lock(data->compile);
        if (data->compile_count == count)
        {
            max++;
            if (max == programmers)
            {
                printf("Simulation stopped due to max compilations\n");
                pthread_mutex_unlock(data->compile);
                set_stop(data,1);
            }
        }
        else
            data->compile_count++;
        pthread_mutex_unlock(data->compile);
        j++;
    }
    return ;
}
