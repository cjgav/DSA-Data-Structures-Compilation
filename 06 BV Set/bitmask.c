// Variation 1
#include <stdio.h>
#include <stdbool.h>

void initialize(unsigned char *set);
void insert(unsigned char *set, int element);
void delete(unsigned char *set, int element);
bool find(unsigned char set, int element);
unsigned char Union(unsigned char A, unsigned char B);
unsigned char intersection(unsigned char A, unsigned char B);
unsigned char difference(unsigned char A, unsigned char B);
void display(unsigned char set);

int main()
{
    unsigned char setA, setB, setC;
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

void initialize(unsigned char *set)
{
    *set = 0;
}
void insert(unsigned char *set, int element)
{
    *set |= (1 << element);
}
void delete(unsigned char *set, int element)
{
    *set &= ~(1 << element);
}
bool find(unsigned char set, int element)
{
    return (set & (1 << element)) != 0;
}
unsigned char Union(unsigned char A, unsigned char B)
{
    return A | B;
}
unsigned char intersection(unsigned char A, unsigned char B)
{
    return A & B;
}
unsigned char difference(unsigned char A, unsigned char B)
{
    return A & ~B;
}
void display(unsigned char set)
{
    printf("{ ");
    bool first = true;
    for (int i = 0; i < 8; i++)
    {
        if (set & (1 << i))
        {
            if (!first)
                printf(", ");
            printf("%d", i);
            first = false;
        }
    }
    printf(" }\n");
}