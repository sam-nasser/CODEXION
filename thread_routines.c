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
                printf("Simulation stopped due to max compilations\n");
                pthread_mutex_unlock(data->compile);
                set_stop(data,1);
            }
        }
        else
            data[j].compile_count++;
        pthread_mutex_unlock(data->compile);
        j++;
    }
    return ;
}
