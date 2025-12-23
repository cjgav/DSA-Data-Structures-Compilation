// Variation 1
#include <stdio.h>
#include <stdlib.h>

#define MAX 4

typedef struct
{
    int elem;
    int next;
} Cell, HeapSpace[MAX];

typedef struct
{
    HeapSpace H;
    int avail;
} VHeap;

typedef int List;

void initialize(VHeap *V);
int allocSpace(VHeap *V);
void deallocSpace(VHeap *V, int index);
void insertFirst(int *L, VHeap *V, int elem);
void insertLast(int *L, VHeap *V, int elem);
void insertPos(int *L, VHeap *V, int elem);
void insertSorted(int *L, VHeap *V, int elem);
void delete(int *L, VHeap *V, int elem);
void deleteAllOccurence(int *L, VHeap *V, int elem);
void display(List L, VHeap *V);

int main()
{
    VHeap V;
    List L = -1; // Initialize the list as empty
    int choice, elem;

    initialize(&V);

    while (1)
    {
        printf("\nMenu:\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Insert in Sorted Order\n");
        printf("5. Delete Element\n");
        printf("6. Delete All Occurrences of Element\n");
        printf("7. Display List\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter element to insert at beginning: ");
            scanf("%d", &elem);
            insertFirst(&L, &V, elem);
            break;
        case 2:
            printf("Enter element to insert at end: ");
            scanf("%d", &elem);
            insertLast(&L, &V, elem);
            break;
        case 3:
            printf("Enter element to insert at position: ");
            scanf("%d", &elem);
            insertPos(&L, &V, elem);
            break;
        case 4:
            printf("Enter element to insert in sorted order: ");
            scanf("%d", &elem);
            insertSorted(&L, &V, elem);
            break;
        case 5:
            printf("Enter element to delete: ");
            scanf("%d", &elem);
            delete(&L, &V, elem);
            break;
        case 6:
            printf("Enter element to delete all occurrences: ");
            scanf("%d", &elem);
            deleteAllOccurence(&L, &V, elem);
            break;
        case 7:
            display(L, &V);
            break;
        case 8:
            exit(0);
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void initialize(VHeap *V)
{
    for (int i = 0; i < MAX - 1; i++)
    {
        V->H[i].next = i + 1;
    }
    V->H[MAX - 1].next = -1; // End of free list
    V->avail = 0;            // Start of free list
}
int allocSpace(VHeap *V)
{
    if (V->avail == -1)
    {
        printf("Heap Overflow\n");
        return -1;
    }
    int index = V->avail;
    V->avail = V->H[index].next;
    return index;
}
void deallocSpace(VHeap *V, int index)
{
    V->H[index].next = V->avail;
    V->avail = index;
}
void insertFirst(int *L, VHeap *V, int elem)
{
    int index = allocSpace(V);
    if (index == -1)
        return;
    V->H[index].elem = elem;
    V->H[index].next = *L;
    *L = index;
}
void insertLast(int *L, VHeap *V, int elem)
{
    int index = allocSpace(V);
    if (index == -1)
        return;
    V->H[index].elem = elem;
    V->H[index].next = -1;
    if (*L == -1)
    {
        *L = index;
    }
    else
    {
        int temp = *L;
        while (V->H[temp].next != -1)
        {
            temp = V->H[temp].next;
        }
        V->H[temp].next = index;
    }
}
void insertPos(int *L, VHeap *V, int elem)
{
    int pos;
    printf("Enter position to insert (0-based index): ");
    scanf("%d", &pos);
    if (pos < 0)
    {
        printf("Invalid position\n");
        return;
    }
    if (pos == 0)
    {
        insertFirst(L, V, elem);
        return;
    }
    int index = allocSpace(V);
    if (index == -1)
        return;
    V->H[index].elem = elem;
    int temp = *L;
    for (int i = 0; i < pos - 1; i++)
    {
        if (temp == -1)
        {
            printf("Position out of bounds\n");
            deallocSpace(V, index);
            return;
        }
        temp = V->H[temp].next;
    }
    if (temp == -1)
    {
        printf("Position out of bounds\n");
        deallocSpace(V, index);
        return;
    }
    V->H[index].next = V->H[temp].next;
    V->H[temp].next = index;
}
void insertSorted(int *L, VHeap *V, int elem)
{
    int index = allocSpace(V);
    if (index == -1)
        return;
    V->H[index].elem = elem;
    if (*L == -1 || V->H[*L].elem >= elem)
    {
        V->H[index].next = *L;
        *L = index;
        return;
    }
    int temp = *L;
    while (V->H[temp].next != -1 && V->H[V->H[temp].next].elem < elem)
    {
        temp = V->H[temp].next;
    }
    V->H[index].next = V->H[temp].next;
    V->H[temp].next = index;
}
void delete(int *L, VHeap *V, int elem)
{
    if (*L == -1)
    {
        printf("List is empty\n");
        return;
    }
    int temp = *L, prev = -1;
    while (temp != -1 && V->H[temp].elem != elem)
    {
        prev = temp;
        temp = V->H[temp].next;
    }
    if (temp == -1)
    {
        printf("Element not found\n");
        return;
    }
    if (prev == -1)
    {
        *L = V->H[temp].next;
    }
    else
    {
        V->H[prev].next = V->H[temp].next;
    }
    deallocSpace(V, temp);
}
void deleteAllOccurence(int *L, VHeap *V, int elem)
{
    if (*L == -1)
    {
        printf("List is empty\n");
        return;
    }
    int temp = *L, prev = -1;
    while (temp != -1)
    {
        if (V->H[temp].elem == elem)
        {
            if (prev == -1)
            {
                *L = V->H[temp].next;
                deallocSpace(V, temp);
                temp = *L;
            }
            else
            {
                V->H[prev].next = V->H[temp].next;
                deallocSpace(V, temp);
                temp = V->H[prev].next;
            }
        }
        else
        {
            prev = temp;
            temp = V->H[temp].next;
        }
    }
}
void display(List L, VHeap *V)
{
    if (L == -1)
    {
        printf("List is empty\n");
        return;
    }
    int temp = L;
    printf("List elements: ");
    while (temp != -1)
    {
        printf("%d -> ", V->H[temp].elem);
        temp = V->H[temp].next;
    }
    printf("NULL\n");
}
