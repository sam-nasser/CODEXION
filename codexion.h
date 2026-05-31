#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/time.h>

typedef struct s_data
{
    unsigned int             id;
    int             *counter;
    pthread_mutex_t *mutex;
    pthread_mutex_t *print_mutex;
}   t_data;