#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int rows = 3, cols = 4;

int main() {

    //Get the classrooms dimensions
    printf("Enter the number of rows: ");
    scanf("%d", &rows);
    printf("Enter the number of columns: ");
    scanf("&d", &cols);


    // Allocation of the row pointers
    int** array = malloc(rows * sizeof(int*));
    if(array == NULL){
        printf("Memory faile to allocate. \n");
        return 1;
    }

    // Allocation of each rows
    for (int i = 0; i < rows; i++) {
        array[i] = malloc(cols * sizeof(int));
        if(array[i] == NULL){
            printf("Memory failed to allocate for row %d. \n", i);
            for (int j = 0; j < i; j++) {
                free(array[j]);
            }
            free(array);
            return 1;
        }
    }
    //Student ID Input

for(int i = 0; i < rows; i++){
    for(int j =0; j < cols; j++){
        printf("Enter the student IDs for each seat: \n");
        scanf("%d", &array[i][j]);
    }
}

    //Show the seating arrangement
    printf("Seating arrangement:\n");
    for(int i =0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            printf("Seat {%d,%d}: ", i + 1, j+1);
            if(j < cols - 1) {
                printf("%d, ", array[i][j]);
            } else {
                printf("%d\n", array[i][j]);
            }
    
        }
        printf("\n");
        
    }

    // Deallocation
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);

    return 0;
}
