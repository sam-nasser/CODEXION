#include "codexion.h"

void log_state(t_data *data, char *message)
{
    long t = get_time_in_ms();
    int s = t;

    data->start_time = &s;
    pthread_mutex_lock(data->log_mutex);
    printf("%d Thread ID %d %s",*data->start_time ,*data->id ,message);
    pthread_mutex_unlock(data->log_mutex);

}