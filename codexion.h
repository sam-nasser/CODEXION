#ifndef CODEXION_H

#define CODEXION_H

#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>


typedef struct s_queue
{
    int *queue;
    int count;
} t_queue;


typedef struct s_dongle {
    int available;
    int stopping;
    pthread_mutex_t *lock;
    pthread_cond_t  *state;
    t_queue *queue;
} t_dongle;


typedef struct s_data
{
    int             id;
    int             simulation_time;
    int             *stop_simulation;
    char            *message;
    long            last_compile_start;
    int             compile_count;
    pthread_mutex_t *log_mutex;
    pthread_mutex_t *stop_mutex;
    pthread_mutex_t *state_mutex;
    pthread_mutex_t *compile;
    t_dongle *left_dongle;
    t_dongle *right_dongle;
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
void    set_stop(t_data *data, int value);
long    compile_time(t_data *data);
long    get_time_in_ms(void);
void    monitor(t_data *data);
void    *monitor_routine(void *arg);
int     get_stop(t_data *data);
void    set_last_compile(t_data *data);
void    compiles_required(t_data *data);
int     take_dongle(t_dongle *dongle, t_data *data);
int     release_dongle(t_dongle *dongle);
int     coder_routine(t_data *data);
void    *compiling(void *arg);
void    wake_all_coders(t_data *data);
void    enqueue(t_queue *queue, int id);
void    dequeue(t_queue *queue);
void    remove_from_queue(t_queue *queue, int coder_id);
void    stop_all_dongles(t_data *data);
void    insert(int *arr, int *count, int value);
void    sift_up(int *heap, int value);
void    sift_down(int *arr, int count);


#endif