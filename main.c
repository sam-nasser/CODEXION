#include "codexion.h"


int main()
{
    int i, j;
    int status, mon;
    long simulation_time;
    int sim;
    int number_of_coders;

    t_dongle dongle[4];
    t_queue queue[4];
    pthread_mutex_t lock[4];
    pthread_mutex_t log_mutex;
    pthread_mutex_t state_mutex;
    pthread_mutex_t stop_mutex;
    pthread_mutex_t compile;
    pthread_cond_t state[4];
    pthread_t monitor;
    t_data data[4];
    pthread_t thread[4];

    i = 0;
    number_of_coders = 4;

    pthread_mutex_init(&compile, NULL);
    pthread_mutex_init(&stop_mutex, NULL);
    pthread_mutex_init(&log_mutex, NULL);
    pthread_mutex_init(&state_mutex, NULL);

    simulation_time = get_time_in_ms();
    sim = 0;


    while (i < number_of_coders)
    {
        pthread_mutex_init(&lock[i], NULL);
        pthread_cond_init(&state[i], NULL);

        dongle[i].lock = &lock[i];
        dongle[i].stopping = 0;
        dongle[i].state = &state[i];
        dongle[i].available = 1;
        dongle[i].queue = &queue[i];
        dongle[i].cooldown_until = 0;

        queue[i].count = 0;
        queue[i].next_sequence = 0;
        queue[i].queue = malloc(sizeof(t_request) * number_of_coders);
        if (!queue[i].queue)
            return (-1);

        data[i].scheduler = EDF;
        data[i].time_to_compile = 1000;
        data[i].time_to_debug = 2000;
        data[i].time_to_refactor = 3000;
        data[i].dongle_cooldown = 5000;
        data[i].simulation_time = simulation_time;
        data[i].left_dongle = &dongle[i];
        data[i].right_dongle = &dongle[(i + 1) % number_of_coders];
        data[i].id = i + 1;
        data[i].log_mutex = &log_mutex;
        data[i].state_mutex = &state_mutex;
        data[i].stop_mutex = &stop_mutex;
        data[i].compile = &compile;
        data[i].number_of_compiles_required = 6;
        data[i].last_compile_start = simulation_time;
        data[i].stop_simulation = &sim;
        data[i].time_to_burnout = 10000;
        data[i].compile_count = 0;
        data[i].number_of_coders = number_of_coders;

        i++;
    }

    i = 0;
    while (i < number_of_coders)
    {
        status = pthread_create(&thread[i], NULL, compiling, &data[i]);
        if (status != 0)
            return (-1);
        i++;
    }


    mon = pthread_create(&monitor, NULL, monitor_routine, data);
    if (mon != 0)
        return (-1);

    pthread_join(monitor, NULL);

    j = 0;
    while (j < number_of_coders)
    {
        pthread_join(thread[j], NULL);
        j++;
    }

    j = 0;
    while (j < number_of_coders)
    {
        pthread_cond_destroy(&state[j]);
        pthread_mutex_destroy(&lock[j]);
        free(queue[j].queue);
        j++;
    }

    pthread_mutex_destroy(&compile);
    pthread_mutex_destroy(&log_mutex);
    pthread_mutex_destroy(&state_mutex);
    pthread_mutex_destroy(&stop_mutex);

    return (0);
}