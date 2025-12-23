#include <stdio.h>
#include <stdbool.h>
#define MAX 10
#define EMPTY 0
#define DELETED -1

typedef struct
{
    int table[MAX];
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

    insert(&myDict, 60);
    printf("\nAfter inserting 60:\n");
    display(myDict);

    return 0;
}

void initialize(Dictionary *D)
{
    for (int i = 0; i < MAX; i++)
    {
        D->table[i] = EMPTY;
    }
}

int hash(int key)
{
    return key % MAX;
}

void insert(Dictionary *D, int element)
{
    int index = hash(element);
    int start = index;

    while (D->table[index] != EMPTY && D->table[index] != DELETED)
    {
        if (D->table[index] == element)
            return;
        index = (index + 1) % MAX;
        if (index == start)
            return;
    }
    D->table[index] = element;
}

void delete(Dictionary *D, int element)
{
    int index = hash(element);
    int start = index;

    while (D->table[index] != EMPTY)
    {
        if (D->table[index] == element)
        {
            D->table[index] = DELETED;
            return;
        }
        index = (index + 1) % MAX;
        if (index == start)
            return;
    }
}

bool member(Dictionary D, int element)
{
    int index = hash(element);
    int start = index;

    while (D.table[index] != EMPTY)
    {
        if (D.table[index] == element)
        {
            return true;
        }
        index = (index + 1) % MAX;
        if (index == start)
            break;
    }
    return false;
}

void display(Dictionary D)
{
    for (int i = 0; i < MAX; i++)
    {
        if (D.table[i] == EMPTY)
            printf("[%d]: EMPTY\n", i);
        else if (D.table[i] == DELETED)
            printf("[%d]: DELETED\n", i);
        else
            printf("[%d]: %d\n", i, D.table[i]);
    }
}