#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/time.h>

typedef struct s_data
{
    int             *counter;
    pthread_mutex_t *mutex;
}   t_data;