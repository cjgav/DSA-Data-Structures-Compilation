#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10

typedef struct node
{
    int data;
    struct node *next;
} Node;

typedef struct
{
    Node *table[MAX];
} Dictionary;

void initialize(Dictionary *D);
int hash(int key);
void insert(Dictionary *D, int element);
void delete(Dictionary *D, int element);
bool member(Dictionary D, int element);
void display(Dictionary D);

int main()
{
    Dictionary myDict;
    initialize(&myDict);

    insert(&myDict, 10);
    insert(&myDict, 20);
    insert(&myDict, 33);
    insert(&myDict, 43);
    insert(&myDict, 55);

    printf("Dictionary Content:\n");
    display(myDict);

    if (member(myDict, 43))
        printf("Element 43 is in the dictionary\n");
    else
        printf("Element 43 is not in the dictionary\n");

    delete(&myDict, 20);
    printf("\nAfter deleting 20:\n");
    display(myDict);

    return 0;
}

void initialize(Dictionary *D)
{
    for (int i = 0; i < MAX; i++)
    {
        D->table[i] = NULL;
    }
}

int hash(int key)
{
    return key % MAX;
}

void insert(Dictionary *D, int element)
{
    int index = hash(element);
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = D->table[index];
    D->table[index] = newNode;
}

void delete(Dictionary *D, int element)
{
    int index = hash(element);
    Node *current = D->table[index];
    Node *prev = NULL;

    while (current != NULL && current->data != element)
    {
        prev = current;
        current = current->next;
    }

    if (current != NULL)
    {
        if (prev == NULL)
        {
            D->table[index] = current->next;
        }
        else
        {
            prev->next = current->next;
        }
        free(current);
    }
}

bool member(Dictionary D, int element)
{
    int index = hash(element);
    Node *current = D.table[index];
    while (current != NULL)
    {
        if (current->data == element)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

void display(Dictionary D)
{
    for (int i = 0; i < MAX; i++)
    {
        printf("[%d]: ", i);
        Node *current = D.table[i];
        while (current != NULL)
        {
            printf("%d -> ", current->data);
            current = current->next;
        }
        printf("NULL\n");
    }
}