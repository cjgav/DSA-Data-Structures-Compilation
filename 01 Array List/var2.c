#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct
{
    int arr[MAX];
    int count;
} Etype, *EPtr;

EPtr L;

void initialize(EPtr L);
int insertPos(EPtr L, int data, int position);
void deletePos(EPtr L, int position);
int locate(EPtr L, int data);
int retrieve(EPtr L, int position);
void insertSorted(EPtr L, int data);
void display(EPtr L);
void makeNULL(EPtr L);

int main()
{
    L = (EPtr)malloc(sizeof(Etype));
    initialize(L);

    insertSorted(L, 5);
    insertSorted(L, 2);
    insertSorted(L, 8);
    insertSorted(L, 1);
    display(L);

    deletePos(L, 2);
    display(L);

    int pos = locate(L, 2);
    printf("Element 2 found at position: %d\n", pos);

    int value = retrieve(L, 1);
    printf("Element at position 1: %d\n", value);

    makeNULL(L);
    display(L);

    free(L);
    return 0;
}

void initialize(EPtr L)
{
    L->count = 0;
}

int insertPos(EPtr L, int data, int position)
{
    if (position < 0 || position > L->count || L->count == MAX)
    {
        printf("Insertion not possible\n");
        return 0;
    }
    for (int i = L->count; i > position; i--)
    {
        L->arr[i] = L->arr[i - 1];
    }
    L->arr[position] = data;
    L->count++;
    return 1;
}

void deletePos(EPtr L, int position)
{
    if (position < 0 || position >= L->count)
    {
        printf("Deletion not possible\n");
        return;
    }
    for (int i = position; i < L->count - 1; i++)
    {
        L->arr[i] = L->arr[i + 1];
    }
    L->count--;
}

int locate(EPtr L, int data)
{
    for (int i = 0; i < L->count; i++)
    {
        if (L->arr[i] == data)
        {
            return i;
        }
    }
    return -1;
}

int retrieve(EPtr L, int position)
{
    if (position < 0 || position >= L->count)
    {
        printf("Retrieval not possible\n");
        return -1;
    }
    return L->arr[position];
}

void insertSorted(EPtr L, int data)
{
    if (L->count == MAX)
    {
        printf("Insertion not possible\n");
        return;
    }
    int position = 0;
    while (position < L->count && L->arr[position] < data)
    {
        position++;
    }
    insertPos(L, data, position);
}

void display(EPtr L)
{
    for (int i = 0; i < L->count; i++)
    {
        printf("%d ", L->arr[i]);
    }
    printf("\n");
}

void makeNULL(EPtr L)
{
    L->count = 0;
}
