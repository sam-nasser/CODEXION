#include "codexion.h"

void *monitor_routine(void *arg)
{
    t_data *data = arg;
    monitor(data);

    return (NULL);
}


void *num_of_compiles(void *arg)
{
    t_data *data = arg;
    compiles_required(data);

    return (NULL);
}


void compiles_required(t_data *data)
{
    int count;
    int programmer;
    int j;
    int max;

    j = 0;
    max = 0;
    programmer = data[0].coder;
    count = data[0].number_of_compiles_required;
    while (j < programmer)
    {
        pthread_mutex_lock(data->compile);
        if (data[j].compile_count == count)
        {
            max++;
            if (max == programmer)
            {
                printf("Simulation stopped due to max compilatipns\n");
                set_stop(data,1);
                pthread_mutex_unlock(data->compile);
                return ;
            }
        }
        pthread_mutex_unlock(data->compile);
        j++;
    }
}
