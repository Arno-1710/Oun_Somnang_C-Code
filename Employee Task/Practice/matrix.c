#include <stdio.h>
#include <stdlib.h>

int main() {
    int row1, col1, row2, col2;

    // Input dimensions of Matrix A
    printf("Enter rows and columns for Matrix A (e.g., 2 3): ");
    scanf("%d %d", &row1, &col1);

    // Input dimensions of Matrix B
    printf("Enter rows and columns for Matrix B (e.g., 3 2): ");
    scanf("%d %d", &row2, &col2);

    // Check if multiplication is possible
    if (col1 != row2) {
        printf("Error: col1 (%d) != row2 (%d). Multiplication impossible.\n", col1, row2);
        return 1;
    }

    // Allocate memory for matrices
    int **A = (int **)malloc(row1 * sizeof(int *));
    int **B = (int **)malloc(row2 * sizeof(int *));
    int **C = (int **)malloc(row1 * sizeof(int *));
    for (int i = 0; i < row1; i++) {
        A[i] = (int *)malloc(col1 * sizeof(int));
        C[i] = (int *)malloc(col2 * sizeof(int));
    }
    for (int i = 0; i < row2; i++) {
        B[i] = (int *)malloc(col2 * sizeof(int));
    }

    // Input elements for Matrix A
    printf("Enter elements for Matrix A:\n");
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col1; j++) {
            printf("A[%d][%d]: ", i, j);
            scanf("%d", &A[i][j]);
        }
    }

    // Input elements for Matrix B
    printf("Enter elements for Matrix B:\n");
    for (int i = 0; i < row2; i++) {
        for (int j = 0; j < col2; j++) {
            printf("B[%d][%d]: ", i, j);
            scanf("%d", &B[i][j]);
        }
    }

    // Initialize product matrix C to 0
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col2; j++) {
            C[i][j] = 0;
        }
    }

    // Multiply matrices
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col2; j++) {
            for (int k = 0; k < col1; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // Print the product matrix C
    printf("\nProduct Matrix (A x B):\n");
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col2; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (int i = 0; i < row1; i++) {
        free(A[i]);
        free(C[i]);
    }
    for (int i = 0; i < row2; i++) {
        free(B[i]);
    }
    free(A);
    free(B);
    free(C);

    return 0;
}