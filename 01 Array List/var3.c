#include <stdio.h>
#include <stdlib.h>
#define LENGTH 10

typedef struct
{
    int *elemPtr;
    int count;
    int max;
} List;

List initialize(List L);
List insertPos(List L, int data, int position);
List deletePos(List L, int position);
int locate(List L, int data);
List insertSorted(List L, int data);
void display(List L);
List resize(List L);

int main()
{
    List L;
    L = initialize(L);

    L = insertSorted(L, 5);
    L = insertSorted(L, 2);
    L = insertSorted(L, 8);
    L = insertSorted(L, 1);

    display(L);

    int pos = locate(L, 8);
    if (pos != -1)
    {
        printf("Element 8 found at position: %d\n", pos);
    }
    else
    {
        printf("Element 8 not found\n");
    }

    L = deletePos(L, 2);
    display(L);

    free(L.elemPtr);
    return 0;
}

List initialize(List L)
{
    L.elemPtr = (int *)malloc(LENGTH * sizeof(int));
    L.count = 0;
    L.max = LENGTH;
    return L;
}

List insertPos(List L, int data, int position)
{
    if (position < 0 || position > L.count)
    {
        printf("Insertion not possible\n");
        return L;
    }
    if (L.count == L.max)
    {
        L = resize(L);
    }
    for (int i = L.count; i > position; i--)
    {
        L.elemPtr[i] = L.elemPtr[i - 1];
    }
    L.elemPtr[position] = data;
    L.count++;
    return L;
}

List deletePos(List L, int position)
{
    if (position < 0 || position >= L.count)
    {
        printf("Deletion not possible\n");
        return L;
    }
    for (int i = position; i < L.count - 1; i++)
    {
        L.elemPtr[i] = L.elemPtr[i + 1];
    }
    L.count--;
    return L;
}

int locate(List L, int data)
{
    for (int i = 0; i < L.count; i++)
    {
        if (L.elemPtr[i] == data)
        {
            return i;
        }
    }
    return -1;
}

List insertSorted(List L, int data)
{
    int position = 0;
    while (position < L.count && L.elemPtr[position] < data)
    {
        position++;
    }
    L = insertPos(L, data, position);
    return L;
}

void display(List L)
{
    for (int i = 0; i < L.count; i++)
    {
        printf("%d ", L.elemPtr[i]);
    }
    printf("\n");
}

List resize(List L)
{
    int newMax = L.max * 2;
    int *newElemPtr = (int *)realloc(L.elemPtr, newMax * sizeof(int));
    if (newElemPtr == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    L.elemPtr = newElemPtr;
    L.max = newMax;
    return L;
}

int main()
{
    List L;
    L = initialize(L);

    L = insertSorted(L, 5);
    L = insertSorted(L, 2);
    L = insertSorted(L, 8);
    L = insertSorted(L, 1);

    display(L);

    int pos = locate(L, 8);
    if (pos != -1)
    {
        printf("Element 8 found at position: %d\n", pos);
    }
    else
    {
        printf("Element 8 not found\n");
    }

    L = deletePos(L, 2);
    display(L);

    free(L.elemPtr);
    return 0;
}