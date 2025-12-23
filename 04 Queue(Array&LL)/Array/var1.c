// Variation 1
#include <stdio.h>
#include <stdbool.h>

#define MAX 10

typedef struct
{
    int items[MAX];
    int count;
} List;

typedef struct
{
    List list;
    int front;
    int rear;
} Queue;

Queue Q;

Queue *initialize();
bool isFull(Queue *q);
bool isEmpty(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);
int front(Queue *q);
void display(Queue *q);

int main()
{
    Q = *initialize();
    int choice, value;

    while (1)
    {
        printf("\n1. Enqueue\n2. Dequeue\n3. Front\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value to enqueue: ");
            scanf("%d", &value);
            enqueue(&Q, value);
            break;
        case 2:
            value = dequeue(&Q);
            if (value != -1)
                printf("Dequeued: %d\n", value);
            break;
        case 3:
            value = front(&Q);
            if (value != -1)
                printf("Front: %d\n", value);
            break;
        case 4:
            display(&Q);
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }
}

Queue *initialize()
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->list.count = 0;
    q->front = -1;
    q->rear = -1;
    return q;
}
bool isFull(Queue *q)
{
    return q->list.count == MAX;
}
bool isEmpty(Queue *q)
{
    return q->list.count == 0;
}
void enqueue(Queue *q, int value)
{
    if (isFull(q))
    {
        printf("Queue is full. Cannot enqueue %d\n", value);
        return;
    }
    if (isEmpty(q))
    {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX;
    q->list.items[q->rear] = value;
    q->list.count++;
    printf("Enqueued: %d\n", value);
}
int dequeue(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }
    int value = q->list.items[q->front];
    q->front = (q->front + 1) % MAX;
    q->list.count--;
    if (isEmpty(q))
    {
        q->front = -1;
        q->rear = -1;
    }
    return value;
}
int front(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue is empty. No front element.\n");
        return -1;
    }
    return q->list.items[q->front];
}
void display(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = 0; i < q->list.count; i++)
    {
        int index = (q->front + i) % MAX;
        printf("%d ", q->list.items[index]);
    }
    printf("\n");
}
