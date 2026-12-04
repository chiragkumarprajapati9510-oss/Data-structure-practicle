#include <stdio.h>
#include <stdlib.h>

struct node {
    int info;
    struct node *left;
    struct node *right;
};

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

    return root;
}

// Pre-order: Root -> Left -> Right
void preorder(struct node *root) {
    if (root != NULL) {
        printf("%d ", root->info);
        preorder(root->left);
        preorder(root->right);
    }
}

// In-order: Left -> Root -> Right
void inorder(struct node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->info);
        inorder(root->right);
    }
}

// Post-order: Left -> Right -> Root
void postorder(struct node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->info);
    }
}

int main() {
    struct node *root = NULL;
    int choice, val;

    do {
        printf("\n===== BST TRAVERSAL MENU =====\n");
        printf("1. Insert node\n");
        printf("2. Pre-order traversal\n");
        printf("3. In-order traversal\n");
        printf("4. Post-order traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                root = insert(root, val);
                printf("%d inserted.\n", val);
                break;
            case 2:
                if (root == NULL)
                    printf("Tree is empty!\n");
                else {
                    printf("Pre-order : ");
                    preorder(root);
                    printf("\n");
                }
                break;
            case 3:
                if (root == NULL)
                    printf("Tree is empty!\n");
                else {
                    printf("In-order  : ");
                    inorder(root);
                    printf("\n");
                }
                break;
            case 4:
                if (root == NULL)
                    printf("Tree is empty!\n");
                else {
                    printf("Post-order: ");
                    postorder(root);
                    printf("\n");
                }
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}