#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fp;
    char name[50], line[100];
    int id, n, i;
    float marks;

    // ---------- WRITE using fprintf ----------
    fp = fopen("student.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nStudent %d\n", i + 1);
        printf("Enter ID: ");
        scanf("%d", &id);
        printf("Enter Name: ");
        scanf("%s", name);
        printf("Enter Marks: ");
        scanf("%f", &marks);

        fprintf(fp, "%d %s %.2f\n", id, name, marks);
    }

    fclose(fp);
    printf("\nData written to student.txt successfully.\n");

    // ---------- READ the file back ----------
    fp = fopen("student.txt", "r");
    if (fp == NULL) {
        printf("Error opening file for reading!\n");
        exit(1);
    }

    printf("\n--- Contents of student.txt ---\n");
    printf("ID\tName\tMarks\n");
    while (fscanf(fp, "%d %s %f", &id, name, &marks) == 3) {
        printf("%d\t%s\t%.2f\n", id, name, marks);
    }

    fclose(fp);

    return 0;
}