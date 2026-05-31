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
    return (NULL);
}

int main()
{
    int counter = 0;
    
    int status, status1, status2, status3;
    pthread_t thread;
    pthread_t thread1;
    pthread_t thread2;
    pthread_t thread3;
    pthread_mutex_t mutex;
    t_data data;

    data.counter = &counter;
    data.mutex = &mutex;
    pthread_mutex_init(&mutex, NULL);
    
    status = pthread_create(&thread, NULL, &increment, &data);
    status1 = pthread_create(&thread1, NULL, &increment, &data);
    status2 = pthread_create(&thread2,NULL,&increment, &data);
    status3 = pthread_create(&thread3,NULL, &increment, &data);
    if (status != 0 || status1 != 0 || status2 != 0 || status3 != 0)
        return -1;
    
    pthread_join(thread, NULL);
    pthread_join(thread1,NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    pthread_mutex_destroy(&mutex);
    printf("%d\n",counter);
    return 0;
}