#include <stdio.h>
#include <stdlib.h>

struct node {
    int info;
    struct node *left;
    struct node *right;
};

struct node *root = NULL;

struct node* createNode(int val) {
    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    newNode->info = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct node* insert(struct node *root, int val) {
    if (root == NULL)
        return createNode(val);

    if (val < root->info)
        root->left = insert(root->left, val);
    else if (val > root->info)
        root->right = insert(root->right, val);
    else
        printf("%d already exists! Duplicate not allowed.\n", val);

    return root;
}

// In-order display (sorted order batavva mate)
void display(struct node *root) {
    if (root != NULL) {
        display(root->left);
        printf("%d ", root->info);
        display(root->right);
    }
}

int main() {
    int n, i, val;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &val);
        root = insert(root, val);
    }

    printf("\nBinary Search Tree created successfully.\n");
    printf("Elements in sorted order: ");
    display(root);
    printf("\n");

    return 0;
}