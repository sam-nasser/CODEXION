#include "codexion.h"

void sift_down(int *arr, int count)
{
    int i, smallest, temp;
    int left_child, right_child;

    i = 0;
    while (1)
    {
        left_child = 2 * i + 1; // child's left index
        right_child = 2 * i + 2; // child's right index
        smallest = i;

        if (left_child < count && arr[left_child] < arr[smallest])
            smallest = left_child;

        if (right_child < count && arr[right_child] < arr[smallest])
            smallest = right_child;

        if (smallest == i)
            break;

        temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;
        i = smallest;
    }
}
