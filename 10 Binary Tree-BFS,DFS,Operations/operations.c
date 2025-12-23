#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node
{
    int data;
    struct node *left;
    struct node *right;
} Node;

Node *createNode(int data);
Node *insert(Node *root, int data);
Node *deleteNode(Node *root, int data);
bool search(Node *root, int data);
int findMin(Node *root);
int findMax(Node *root);
void inorder(Node *root);

int main()
{
    Node *root = NULL;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 20);
    insert(root, 40);
    insert(root, 70);
    insert(root, 60);
    insert(root, 80);

    printf("Tree content (Inorder): ");
    inorder(root);
    printf("\n");

    if (search(root, 40))
        printf("Element 40 found\n");
    else
        printf("Element 40 not found\n");

    printf("Minimum value: %d\n", findMin(root));
    printf("Maximum value: %d\n", findMax(root));

    root = deleteNode(root, 20);
    printf("After deleting 20: ");
    inorder(root);
    printf("\n");

    root = deleteNode(root, 30);
    printf("After deleting 30: ");
    inorder(root);
    printf("\n");

    root = deleteNode(root, 50);
    printf("After deleting 50: ");
    inorder(root);
    printf("\n");

    return 0;
}

Node *createNode(int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node *insert(Node *root, int data)
{
    if (root == NULL)
        return createNode(data);

    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);

    return root;
}

Node *deleteNode(Node *root, int data)
{
    if (root == NULL)
        return root;

    if (data < root->data)
        root->left = deleteNode(root->left, data);
    else if (data > root->data)
        root->right = deleteNode(root->right, data);
    else
    {
        if (root->left == NULL)
        {
            Node *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        int tempVal = findMin(root->right);
        root->data = tempVal;
        root->right = deleteNode(root->right, tempVal);
    }
    return root;
}

bool search(Node *root, int data)
{
    if (root == NULL)
        return false;
    if (root->data == data)
        return true;

    if (data < root->data)
        return search(root->left, data);
    else
        return search(root->right, data);
}

int findMin(Node *root)
{
    Node *current = root;
    while (current && current->left != NULL)
        current = current->left;
    return current->data;
}

int findMax(Node *root)
{
    Node *current = root;
    while (current && current->right != NULL)
        current = current->right;
    return current->data;
}

void inorder(Node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}