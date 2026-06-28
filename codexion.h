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
    int             simulation_time; // simulation timestap
    int             stop_simulation; // flag
    int             coder;
    char            *message;
    pthread_mutex_t *left_dongle;
    pthread_mutex_t *right_dongle;
    pthread_mutex_t *log_mutex;
    pthread_mutex_t *stop_mutex;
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


/*typedef struct s_data
{
    int             number_of_coders;
    int             time_to_burnout;
    int             time_to_compile;
    int             time_to_debug;
    int             time_to_refactor;
    int             number_of_compiles_required;
    int             dongle_coolodwn;
    int             scheduler;
} t_args; */


/* functions */
void    log_state(t_data *data, char *message);
long    get_time_in_ms(void);
void    *coder_routine(void *arg);
int     get_stop(t_data *data);
void    set_stop(t_data *data, int value);
int     burnout_detector();

#endif