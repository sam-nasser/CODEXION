#include "codexion.h"


void *monitor_routine(void *arg)
{
    t_data *data = arg;
    monitor(data);

    return (NULL);
}


void wake_all_coders(t_data *data)
{
    int i;

    i = 0;
    while (data[0].number_of_coders)
    {
        pthread_mutex_lock(data[i].left_dongle->lock);
        pthread_cond_broadcast(data[i].left_dongle->state);
        pthread_mutex_unlock(data[i].left_dongle->lock);
        i++;
    }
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
        pthread_mutex_unlock(data->compile);
        j++;
    }
    return ;
}



