#ifndef CODEXION_H

#define CODEXION_H

#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>

typedef struct s_data
{
    int             id;
    int             start_time;
    int             stop_time;
    int             simulation_time;
    int             stop_simulation;
    int             coder;
    char            *message;
    long            last_compile_start;
    int             compile_count;
    pthread_mutex_t *left_dongle;
    pthread_mutex_t *right_dongle;
    pthread_mutex_t *log_mutex;
    pthread_mutex_t *stop_mutex;
    pthread_mutex_t *state_mutex;
    pthread_mutex_t *compile;
    /* function arguments */
    int             number_of_coders;
    int             time_to_burnout;
    int             time_to_compile;
    int             time_to_debug;
    int             time_to_refactor;
    int             number_of_compiles_required;
    int             dongle_cooldown;
    int             scheduler;
}   t_data;

/* functions */
void    log_state(t_data *data, char *message);
void    *coder_routine(void *arg);
void    set_stop(t_data *data, int value);
long    compile_time(t_data *data);
long    get_time_in_ms(void);
void    monitor(t_data *data);
void    *monitor_routine(void *arg);
int     get_stop(t_data *data);
void    set_last_compile(t_data *data);
void    compiles_required(t_data *data);
void    *num_of_compiles(void *arg);


#endif