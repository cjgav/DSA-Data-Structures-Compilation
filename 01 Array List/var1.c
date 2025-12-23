// Variation 1: List is a static array and accessed by value.
#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct
{
    int arr[MAX];
    int count;
} List;

List L;

List initialize(List L);
List insertPos(List L, int data, int position);
List deletePos(List L, int position);
int locate(List L, int data);
List insertSorted(List L, int data);
void display(List L);

int main()
{
    L = initialize(L);
    L = insertPos(L, 5, 0);
    L = insertPos(L, 10, 1);
    L = insertSorted(L, 7);
    display(L);
    int pos = locate(L, 10);
    printf("Element 10 found at position: %d\n", pos);
    L = deletePos(L, 1);
    display(L);
    return 0;
}

List initialize(List L)
{
    L.count = 0;
    return L;
}

List insertPos(List L, int data, int position)
{
    if (position < 0 || position > L.count || L.count == MAX)
    {
        printf("Insertion not possible\n");
        return L;
    }
    for (int i = L.count; i > position; i--)
    {
        L.arr[i] = L.arr[i - 1];
    }
    L.arr[position] = data;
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
        L.arr[i] = L.arr[i + 1];
    }
    L.count--;
    return L;
}

int locate(List L, int data)
{
    for (int i = 0; i < L.count; i++)
    {
        if (L.arr[i] == data)
        {
            return i;
        }
    }
    return -1;
}

List insertSorted(List L, int data)
{
    if (L.count == MAX)
    {
        printf("Insertion not possible\n");
        return L;
    }
    int position = 0;
    while (position < L.count && L.arr[position] < data)
    {
        position++;
    }
    return insertPos(L, data, position);
}

void display(List L)
{
    for (int i = 0; i < L.count; i++)
    {
        printf("%d ", L.arr[i]);
    }
    printf("\n");
}
