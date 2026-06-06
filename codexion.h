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
    int             *counter;
    int             *start_time;
    int             simulation_time;
    char            *message;
    pthread_mutex_t *mutex;
    pthread_mutex_t *log_mutex;
}   t_data;

/* functions */
void   log_state(t_data *data, char *message);
long   get_time_in_ms(void);

#endif