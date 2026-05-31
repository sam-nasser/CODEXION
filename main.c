#include "codexion.h"

void *increment(void *arg)
{
    int i = 0;
    t_data *data;
    
    data = arg;
    while (i != 5000000)
    {
        pthread_mutex_lock(data->mutex);
        (*data->counter)++;
        pthread_mutex_unlock(data->mutex);
        i++;
    }
    pthread_mutex_lock(data->print_mutex);
    printf("Threading ID %d starts\n",data->id);
    pthread_mutex_unlock(data->print_mutex);

    return (NULL);
}


int main()
{
    int counter = 0;
    pthread_mutex_t mutex;
    pthread_mutex_t print_mutex;
    pthread_t thread[4];
    t_data data[4];
    int status;
    int i;
    unsigned int id = 0;
    
    i = 0;
    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&print_mutex,NULL);
    while (i < 4 && id < 4)
    {
        data[i].counter = &counter;
        data[i].mutex = &mutex;
        data[i].id = id;
        data[i].print_mutex = &print_mutex;
        status = pthread_create(&thread[i], NULL, &increment, &data[id]);
        if (status != 0)
            return -1;
        id++;
        i++;
    }
    while (i--)
    {
        pthread_join(thread[i],NULL);
    }
   
    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&print_mutex);
    
    i = 0;
    while (i < 4)
    {
        
        printf("%lu\n",thread[i]);
        i++;
    }
    return 0;
}