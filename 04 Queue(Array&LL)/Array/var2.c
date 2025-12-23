// Variation 2
#include <stdio.h>
#include <stdbool.h>

#define MAX 10

typedef struct
{
    int items[MAX];
    int front;
    int rear;
} Queue;

Queue Q;

Queue *initialize();
bool isEmpty(Queue *q);
bool isFull(Queue *q);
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
        printf("\n1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Front\n");
        printf("4. Display\n");
        printf("5. Exit\n");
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
            printf("Invalid choice! Please try again.\n");
        }
    }
}

Queue *initialize()
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}
bool isEmpty(Queue *q)
{
    return q->front == -1;
}
bool isFull(Queue *q)
{
    return (q->rear + 1) % MAX == q->front;
}
void enqueue(Queue *q, int value)
{
    if (isFull(q))
    {
        printf("Queue is full!\n");
        return;
    }
    if (isEmpty(q))
    {
        q->front = 0;
        q->rear = (q->rear + 1) % MAX;
        q->items[q->rear] = value;
        printf("Enqueued: %d\n", value);
        return;
    }
    q->rear = (q->rear + 1) % MAX;
    q->items[q->rear] = value;
    printf("Enqueued: %d\n", value);
}
int dequeue(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue is empty!\n");
        return -1;
    }
    int value = q->items[q->front];
    if (q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->front = (q->front + 1) % MAX;
    }
    return value;
}
int front(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->items[q->front];
}
void display(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("Queue elements: ");
    int i = q->front;
    while (true)
    {
        printf("%d ", q->items[i]);
        if (i == q->rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}
