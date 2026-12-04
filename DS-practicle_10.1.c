#include <stdio.h>

#define SIZE 10
#define EMPTY -1

int hashTable[SIZE];

int hashFunction(int key) {
    return key % SIZE;   // Division method
}

void initTable() {
    int i;
    for (i = 0; i < SIZE; i++)
        hashTable[i] = EMPTY;
}

void insert(int key) {
    int index, i, probe;

    index = hashFunction(key);

    for (i = 0; i < SIZE; i++) {
        probe = (index + i) % SIZE;   // linear probing
        if (hashTable[probe] == EMPTY) {
            hashTable[probe] = key;
            if (i == 0)
                printf("%d inserted at index %d.\n", key, probe);
            else
                printf("Collision! %d inserted at index %d (after %d probe(s)).\n", key, probe, i);
            return;
        }
    }
    printf("Hash table is full! Cannot insert %d.\n", key);
}

void search(int key) {
    int index, i, probe;

    index = hashFunction(key);

    for (i = 0; i < SIZE; i++) {
        probe = (index + i) % SIZE;
        if (hashTable[probe] == key) {
            printf("%d found at index %d.\n", key, probe);
            return;
        }
        if (hashTable[probe] == EMPTY)
            break;
    }
    printf("%d not found in hash table.\n", key);
}

void display() {
    int i;
    printf("\nIndex\tValue\n");
    printf("-----------------\n");
    for (i = 0; i < SIZE; i++) {
        if (hashTable[i] == EMPTY)
            printf("%d\t---\n", i);
        else
            printf("%d\t%d\n", i, hashTable[i]);
    }
}

int main() {
    int choice, key;

    initTable();

    do {
        printf("\n===== HASH TABLE MENU =====\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &key);
                insert(key);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(key);
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}