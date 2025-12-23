// Variation 1
#include <stdio.h>
#include <stdbool.h>

#define MAX 10

typedef struct
{
    int items[MAX];
    int top;
} Stack;

Stack S;

Stack *initialize();
bool isFull(Stack *s);
bool isEmpty(Stack *s);
void push(Stack *s, int value);
int pop(Stack *s);
int peek(Stack *s);
void display(Stack *s);

int main()
{
    S = *initialize();
    int choice, value;

    while (1)
    {
        printf("\nMenu:\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value to push: ");
            scanf("%d", &value);
            push(&S, value);
            break;
        case 2:
            value = pop(&S);
            if (value != -1)
                printf("Popped: %d\n", value);
            break;
        case 3:
            value = peek(&S);
            if (value != -1)
                printf("Top element: %d\n", value);
            break;
        case 4:
            display(&S);
            break;
        case 5:
            return 0;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
}

Stack *initialize()
{
    Stack *s = (Stack *)malloc(sizeof(Stack));
    s->top = -1;
    return s;
}
bool isFull(Stack *s)
{
    return s->top == MAX - 1;
}
bool isEmpty(Stack *s)
{
    return s->top == -1;
}
void push(Stack *s, int value)
{
    if (isFull(s))
    {
        printf("Stack Overflow! Cannot push %d\n", value);
        return;
    }
    s->items[++(s->top)] = value;
    printf("%d pushed to stack\n", value);
}
int pop(Stack *s)
{
    if (isEmpty(s))
    {
        printf("Stack Underflow! Cannot pop\n");
        return -1;
    }
    return s->items[(s->top)--];
}
int peek(Stack *s)
{
    if (isEmpty(s))
    {
        printf("Stack is empty! Cannot peek\n");
        return -1;
    }
    return s->items[s->top];
}
void display(Stack *s)
{
    if (isEmpty(s))
    {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = s->top; i >= 0; i--)
    {
        printf("%d ", s->items[i]);
    }
    printf("\n");
}