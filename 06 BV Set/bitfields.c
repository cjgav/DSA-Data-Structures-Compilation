// Variation 2
#include <stdio.h>
#include <stdbool.h>

typedef struct
{
    unsigned char bits;
} BitField;

void initialize(BitField *set);
void insert(BitField *set, int element);
void delete(BitField *set, int element);
bool find(BitField set, int element);
BitField Union(BitField A, BitField B);
BitField intersection(BitField A, BitField B);
BitField difference(BitField A, BitField B);
void display(BitField set);

int main()
{
    BitField setA, setB, setC;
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
void initialize(BitField *set)
{
    set->bits = 0;
}
void insert(BitField *set, int element)
{
    set->bits |= (1 << element);
}
void delete(BitField *set, int element)
{
    set->bits &= ~(1 << element);
}
bool find(BitField set, int element)
{
    return (set.bits & (1 << element)) != 0;
}
BitField Union(BitField A, BitField B)
{
    BitField result;
    result.bits = A.bits | B.bits;
    return result;
}
BitField intersection(BitField A, BitField B)
{
    BitField result;
    result.bits = A.bits & B.bits;
    return result;
}
BitField difference(BitField A, BitField B)
{
    BitField result;
    result.bits = A.bits & ~B.bits;
    return result;
}
void display(BitField set)
{
    printf("{ ");
    for (int i = 0; i < 8; i++)
    {
        if (set.bits & (1 << i))
            printf("%d ", i);
    }
    printf("}\n");
}
