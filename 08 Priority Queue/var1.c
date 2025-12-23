#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node
{
    int data;
    int priority;
    struct node *next;
} Node;

typedef struct
{
    Node *front;
} PriorityQueue;

void initialize(PriorityQueue *PQ);
void enqueue(PriorityQueue *PQ, int data, int priority);
int dequeue(PriorityQueue *PQ);
int peek(PriorityQueue *PQ);
void display(PriorityQueue *PQ);

int main()
{
    PriorityQueue PQ;
    initialize(&PQ);

    enqueue(&PQ, 10, 2); // Priority 2
    enqueue(&PQ, 20, 1); // Priority 1 (Higher importance)
    enqueue(&PQ, 30, 3); // Priority 3

    printf("Priority Queue (Linked List):\n");
    display(&PQ);

    printf("Dequeued: %d\n", dequeue(&PQ)); // Should remove 20 (Priority 1)

    printf("After Dequeue:\n");
    display(&PQ);

    return 0;
}

void initialize(PriorityQueue *PQ)
{
    PQ->front = NULL;
}

void enqueue(PriorityQueue *PQ, int data, int priority)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->priority = priority;
    newNode->next = NULL;

    if (PQ->front == NULL || priority < PQ->front->priority)
    {
        newNode->next = PQ->front;
        PQ->front = newNode;
    }
    else
    {
        Node *current = PQ->front;
        while (current->next != NULL && current->next->priority <= priority)
        {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

int dequeue(PriorityQueue *PQ)
{
    if (PQ->front == NULL)
        return -1;

    Node *temp = PQ->front;
    int data = temp->data;
    PQ->front = PQ->front->next;
    free(temp);
    return data;
}

int peek(PriorityQueue *PQ)
{
    if (PQ->front == NULL)
        return -1;
    return PQ->front->data;
}

void display(PriorityQueue *PQ)
{
    Node *current = PQ->front;
    printf("Front -> ");
    while (current != NULL)
    {
        printf("[%d | P:%d] -> ", current->data, current->priority);
        current = current->next;
    }
    printf("NULL\n");
}