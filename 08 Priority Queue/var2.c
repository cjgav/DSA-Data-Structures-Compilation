#include <stdio.h>
#include <stdlib.h>
#define MAX 20

typedef struct
{
    int tree[MAX];
    int count;
} PriorityQueue;

void initialize(PriorityQueue *PQ);
void enqueue(PriorityQueue *PQ, int value);
int dequeue(PriorityQueue *PQ);
void display(PriorityQueue PQ);

int main()
{
    PriorityQueue PQ;
    initialize(&PQ);

    enqueue(&PQ, 10);
    enqueue(&PQ, 5); // 5 is smaller, so it bubbles to top
    enqueue(&PQ, 20);
    enqueue(&PQ, 2); // 2 is smallest, becomes new root

    printf("Priority Queue (Min Heap):\n");
    display(PQ);

    printf("Dequeued Min: %d\n", dequeue(&PQ)); // Should return 2

    printf("After Dequeue:\n");
    display(PQ);

    return 0;
}

void initialize(PriorityQueue *PQ)
{
    PQ->count = 0;
}

void enqueue(PriorityQueue *PQ, int value)
{
    if (PQ->count == MAX)
        return;

    int i = PQ->count;
    PQ->tree[i] = value;
    PQ->count++;

    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (PQ->tree[i] < PQ->tree[parent])
        {
            int temp = PQ->tree[i];
            PQ->tree[i] = PQ->tree[parent];
            PQ->tree[parent] = temp;
            i = parent;
        }
        else
        {
            break;
        }
    }
}

int dequeue(PriorityQueue *PQ)
{
    if (PQ->count == 0)
        return -1;

    int min = PQ->tree[0];
    int last = PQ->tree[PQ->count - 1];
    PQ->count--;
    PQ->tree[0] = last;

    int i = 0;
    while (i * 2 + 1 < PQ->count)
    {
        int left = i * 2 + 1;
        int right = i * 2 + 2;
        int smallest = left;

        if (right < PQ->count && PQ->tree[right] < PQ->tree[left])
        {
            smallest = right;
        }

        if (PQ->tree[i] <= PQ->tree[smallest])
        {
            break;
        }

        int temp = PQ->tree[i];
        PQ->tree[i] = PQ->tree[smallest];
        PQ->tree[smallest] = temp;
        i = smallest;
    }

    return min;
}

void display(PriorityQueue PQ)
{
    printf("[ ");
    for (int i = 0; i < PQ.count; i++)
    {
        printf("%d ", PQ.tree[i]);
    }
    printf("]\n");
}