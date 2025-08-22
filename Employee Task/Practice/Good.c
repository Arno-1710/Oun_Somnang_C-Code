#include <stdio.h>
#include <stdlib.h>

int main(){
    int number;
    printf("How many number do you want to enter? ");
    scanf("%d", &number);
    int *numbers = (int *)malloc(number *sizeof(int));
    if(numbers == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }
    printf("Enter %d numbers:\n", number);
    for( int i = 0; i < number; i++){
        printf("Number %d: ", i + 1);
        scanf("%d", &numbers[i]);
    
    }
    printf("You entered:\n");
    for(int i = 0; i < number; i++){
        printf("%d ", numbers[i]);
    }
    printf("\n");
    free(numbers);
    printf("Memory freed successfully.\n");
    return 0;

;
}