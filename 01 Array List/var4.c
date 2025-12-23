#include <stdio.h>
#include <stdlib.h>
#define LENGTH 10

typedef struct
{
    int *elemPtr;
    int count;
    int max;
} List;

void initialize(List *L);
int insertPos(List *L, int data, int position);
void deletePos(List *L, int position);
int locate(List *L, int data);
int retrieve(List *L, int position);
void insertSorted(List *L, int data);
void display(List *L);
void resize(List *L);
void makeNULL(List *L);

int main()
{
    List L;
    initialize(&L);

    insertSorted(&L, 5);
    insertSorted(&L, 2);
    insertSorted(&L, 8);
    insertSorted(&L, 1);

    display(&L);

    deletePos(&L, 2);
    display(&L);

    int pos = locate(&L, 2);
    printf("Element 2 found at position: %d\n", pos);

    int value = retrieve(&L, 1);
    printf("Element at position 1: %d\n", value);

    makeNULL(&L);
    display(&L);

    free(L.elemPtr);
    return 0;
}

void initialize(List *L)
{
    L->elemPtr = (int *)malloc(LENGTH * sizeof(int));
    L->count = 0;
    L->max = LENGTH;
}

int insertPos(List *L, int data, int position)
{
    if (position < 0 || position > L->count)
    {
        printf("Insertion not possible\n");
        return 0;
    }
    if (L->count == L->max)
    {
        resize(L);
    }
    for (int i = L->count; i > position; i--)
    {
        L->elemPtr[i] = L->elemPtr[i - 1];
    }
    L->elemPtr[position] = data;
    L->count++;
    return 1;
}

void deletePos(List *L, int position)
{
    if (position < 0 || position >= L->count)
    {
        printf("Deletion not possible\n");
        return;
    }
    for (int i = position; i < L->count - 1; i++)
    {
        L->elemPtr[i] = L->elemPtr[i + 1];
    }
    L->count--;
}

int locate(List *L, int data)
{
    for (int i = 0; i < L->count; i++)
    {
        if (L->elemPtr[i] == data)
        {
            return i;
        }
    }
    return -1;
}

int retrieve(List *L, int position)
{
    if (position < 0 || position >= L->count)
    {
        printf("Retrieval not possible\n");
        return -1;
    }
    return L->elemPtr[position];
}

void insertSorted(List *L, int data)
{
    int position = 0;
    while (position < L->count && L->elemPtr[position] < data)
    {
        position++;
    }
    insertPos(L, data, position);
}

void display(List *L)
{
    if (L->count == 0)
    {
        printf("List is empty\n");
        return;
    }
    printf("List elements: ");
    for (int i = 0; i < L->count; i++)
    {
        printf("%d ", L->elemPtr[i]);
    }
    printf("\n");
}

void resize(List *L)
{
    L->max *= 2;
    L->elemPtr = (int *)realloc(L->elemPtr, L->max * sizeof(int));
    if (L->elemPtr == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

void makeNULL(List *L)
{
    L->count = 0;
}
