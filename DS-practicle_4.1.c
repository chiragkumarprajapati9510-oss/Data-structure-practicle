#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *lptr;
    int info;
    struct node *rptr;
};

struct node *head = NULL;

struct node* createNode(int val) {
    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    newNode->info = val;
    newNode->lptr = NULL;
    newNode->rptr = NULL;
    return newNode;
}

int countNodes() {
    int c = 0;
    struct node *temp = head;
    while (temp != NULL) {
        c++;
        temp = temp->rptr;
    }
    return c;
}

// (a) Insert at front
void insertFront(int val) {
    struct node *newNode = createNode(val);
    newNode->rptr = head;
    if (head != NULL)
        head->lptr = newNode;
    head = newNode;
    printf("%d inserted at front.\n", val);
}

// (b) Insert at end
void insertEnd(int val) {
    struct node *newNode = createNode(val);
    struct node *temp;
    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->rptr != NULL)
            temp = temp->rptr;
        temp->rptr = newNode;
        newNode->lptr = temp;
    }
    printf("%d inserted at end.\n", val);
}

// (c) Delete last node
void deleteLast() {
    struct node *temp;
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    temp = head;
    if (head->rptr == NULL) {
        head = NULL;
    } else {
        while (temp->rptr != NULL)
            temp = temp->rptr;
        temp->lptr->rptr = NULL;
    }
    printf("%d deleted (last node).\n", temp->info);
    free(temp);
}

// (d) Delete node before specified position
void deleteBefore(int pos) {
    int n = countNodes(), i;
    struct node *p, *target;

    if (pos < 2 || pos > n) {
        printf("Invalid position! (valid: 2 to %d)\n", n);
        return;
    }
    p = head;
    for (i = 1; i < pos; i++)
        p = p->rptr;

    target = p->lptr;   // node before position
    if (target == head) {
        head = p;
        p->lptr = NULL;
    } else {
        target->lptr->rptr = p;
        p->lptr = target->lptr;
    }
    printf("%d deleted (node before position %d).\n", target->info, pos);
    free(target);
}

void display() {
    struct node *temp = head;
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    printf("Doubly Linked List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->info);
        temp = temp->rptr;
    }
    printf("NULL\n");
}

int main() {
    int choice, val, pos;

    do {
        printf("\n===== DOUBLY LINKED LIST MENU =====\n");
        printf("1. Insert at front\n");
        printf("2. Insert at end\n");
        printf("3. Delete last node\n");
        printf("4. Delete node before specified position\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertFront(val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertEnd(val);
                break;
            case 3:
                deleteLast();
                break;
            case 4:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteBefore(pos);
                break;
            case 5:
                display();
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}