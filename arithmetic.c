#include <stdio.h>

#define ROWS 3
#define COLS 3

void printArray(float arr[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%8.2f", arr[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    float array1[ROWS][COLS] = {
        {5.0, 8.0, 2.0},
        {3.0, 1.0, 7.0},
        {4.0, 6.0, 9.0}
    };
    
    float array2[ROWS][COLS] = {
        {2.0, 3.0, 1.0},
        {4.0, 5.0, 2.0},
        {1.0, 3.0, 4.0}
    };
    
    float addition[ROWS][COLS];
    float subtraction[ROWS][COLS];
    float multiplication[ROWS][COLS];
    float division[ROWS][COLS];
    
    // Perform operations
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Addition
            addition[i][j] = array1[i][j] + array2[i][j];
            
            // Subtraction
            subtraction[i][j] = array1[i][j] - array2[i][j];
            
            // Multiplication
            multiplication[i][j] = array1[i][j] * array2[i][j];
            
            // Division (check for division by zero)
            if (array2[i][j] != 0) {
                division[i][j] = array1[i][j] / array2[i][j];
            } else {
                division[i][j] = 0; // Handle division by zero
            }
        }
    }
    
    // Print original arrays
    printf("Array 1:\n");
    printArray(array1);
    
    printf("Array 2:\n");
    printArray(array2);
    
    // Print results
    printf("Addition:\n");
    printArray(addition);
    
    printf("Subtraction:\n");
    printArray(subtraction);
    
    printf("Multiplication:\n");
    printArray(multiplication);
    
    printf("Division:\n");
    printArray(division);
    
    return 0;
}