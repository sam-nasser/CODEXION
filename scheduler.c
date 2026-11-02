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


void remove_from_queue(t_queue *queue, int coder_id)
{
    int i;

    i = 0;
    while (i < queue->count && queue->queue[i] != coder_id)
        i++;

    while (i < queue->count - 1)
    {
        if (i == queue->count)
            return ;
        queue->queue[i] = queue->queue[i + 1];
        i++;
    }

    queue->count--;
}


void insert(int *arr, int *count, int value)
{
    int i;
   
    i = *count;
    arr[i] = value;
    (*count)++;
    
    sift_up(arr, i);
}


void sift_up(int *heap, int value)
{
    int i;
    int parent; // sifting up;
    int temp;

    i = value;

    while (i > 0)
    {
       /* get the parent */ 
        parent = (i - 1) / 2;
        if (heap[parent] <= heap[i])
            break;

        temp = heap[parent];
        heap[parent] = heap[i];
        heap[i] = temp;

        i = parent; // updates the current position after we'Ve moved the the inserted value upoward
    }
}


// connect dongles together
// each dongle usb sitck needs a queue.
// since queue (number of coders) are waiting for the dongle)

