#include <stdio.h>

int main(){
    int arr[5];
    int i;
    int evenCount = 0;
    int oddCount = 0;

    //Input the five elements
    printf("Enter 5 numbers:\n");
    for(int i = 0; i<5; i++){
        printf("Number %d: \n", i + 1);
        scanf("%d", &arr[i]);

    }
    //pointer to the first element
    int *ptr = arr;
    //Count even and odd numbers together
    for(i = 0; i < 5; i++){
        if(*(ptr + i) % 2 == 0){
            evenCount++;
        } else {
            oddCount++;
        }

    }
    printf("Even numbers: %d\n", evenCount);
    printf("Odd numbers: %d\n", oddCount);
    return 0;

}