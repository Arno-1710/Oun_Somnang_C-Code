#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    char name[50];
    int salary;
} Employees;

int main() {
    int n_size = 2;
    Employees *n = malloc(n_size * sizeof(Employees));
    if (n == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Input for the first 2 employees
    for (int i = 0; i < n_size; i++) {
        printf("===[Enter the name of employee]=== %d: ", i + 1);
        getchar(); // Clear newline from previous input
        fgets(n[i].name, sizeof(n[i].name), stdin);
        n[i].name[strcspn(n[i].name, "\n")] = 0;

        printf("Enter the salary of employee %d: ", i + 1);
        scanf("%d", &n[i].salary);
    }

    // Expand array to 5 employees
    n_size = 5;
    Employees *tmp = realloc(n, n_size * sizeof(Employees));
    if (tmp == NULL) {
        printf("Memory reallocation failed.\n");
        free(n);
        return 1;
    }
    n = tmp;

    // Input for the remaining 3 employees
    for (int i = 2; i < n_size; i++) {
        printf("===[Enter the name of employee]=== %d: ", i + 1);
        getchar(); // Clear newline from previous input
        fgets(n[i].name, sizeof(n[i].name), stdin);
        n[i].name[strcspn(n[i].name, "\n")] = 0;

        printf("===[Enter the salary of employee]=== %d: ", i + 1);
        scanf("%d", &n[i].salary);
    }

    // Display all the Employees details as a table
    printf("\n%-12s | %-20s | %-10s\n", "Employee No", "Name", "Salary");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < n_size; i++) {
        printf("%-12d | %-20s | %-10d\n", i + 1, n[i].name, n[i].salary);
    }

    // Free the allocated memory
    free(n);
    n = NULL;
    return 0;
}