#include "codexion.h"


void enqueue(t_queue *queue, int id)
{
    queue->queue[queue->count] = id;
    queue->count++;
}


void dequeue(t_queue *queue)
{
    int i;

    i = 0;
    if (queue->count == 0)
        return ;
    
    while (i < queue->count - 1)
    {
        queue->queue[i] = queue->queue[i + 1];
        i++;
    }
    queue->count--;
}


// connect dongles together
// each dongle usb sitck needs a queue.
// since queue (number of coders) are waiting for the dongle)

