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
