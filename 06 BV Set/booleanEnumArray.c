// Variation 3
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define ARRAY_SIZE 8

typedef bool SET[ARRAY_SIZE];
typedef enum
{
    BOOL_FALSE,
    BOOL_TRUE
} Bool;
typedef struct
{
    Bool elements[ARRAY_SIZE];
} BoolArraySet;

void initialize(BoolArraySet *set);
void insert(BoolArraySet *set, int element);
void delete(BoolArraySet *set, int element);
Bool find(BoolArraySet set, int element);
BoolArraySet Union(BoolArraySet A, BoolArraySet B);
BoolArraySet intersection(BoolArraySet A, BoolArraySet B);
BoolArraySet difference(BoolArraySet A, BoolArraySet B);
void display(BoolArraySet set);

int main()
{
    BoolArraySet setA, setB, setC;
    initialize(&setA);
    initialize(&setB);
    insert(&setA, 3);
    insert(&setA, 5);
    insert(&setA, 7);
    insert(&setB, 1);
    insert(&setB, 3);
    insert(&setB, 5);
    printf("Set A: ");
    display(setA);
    printf("Set B: ");
    display(setB);
    setC = Union(setA, setB);
    printf("Union of A and B: ");
    display(setC);
    setC = intersection(setA, setB);
    printf("Intersection of A and B: ");
    display(setC);
    setC = difference(setA, setB);
    printf("Difference of A and B (A - B): ");
    display(setC);
    if (find(setA, 3))
        printf("Element 3 is in Set A\n");
    else
        printf("Element 3 is not in Set A\n");
    delete(&setA, 3);
    printf("Set A after deleting element 3: ");
    display(setA);
    return 0;
}

void initialize(BoolArraySet *set)
{
    memset(set->elements, BOOL_FALSE, sizeof(set->elements));
}
void insert(BoolArraySet *set, int element)
{
    if (element >= 0 && element < ARRAY_SIZE)
        set->elements[element] = BOOL_TRUE;
}

void delete(BoolArraySet *set, int element)
{
    if (element >= 0 && element < ARRAY_SIZE)
        set->elements[element] = BOOL_FALSE;
}

Bool find(BoolArraySet set, int element)
{
    if (element >= 0 && element < ARRAY_SIZE)
        return set.elements[element];
    return BOOL_FALSE;
}
BoolArraySet Union(BoolArraySet A, BoolArraySet B)
{
    BoolArraySet result;
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        result.elements[i] = A.elements[i] || B.elements[i];
    }
    return result;
}
BoolArraySet intersection(BoolArraySet A, BoolArraySet B)
{
    BoolArraySet result;
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        result.elements[i] = A.elements[i] && B.elements[i];
    }
    return result;
}
BoolArraySet difference(BoolArraySet A, BoolArraySet B)
{
    BoolArraySet result;
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        result.elements[i] = A.elements[i] && !B.elements[i];
    }
    return result;
}
void display(BoolArraySet set)
{
    printf("{ ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        if (set.elements[i])
        {
            printf("%d ", i);
        }
    }
    printf("}\n");
}
