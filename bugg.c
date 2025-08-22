#include <stdio.h>

// Print all array elements and their address 
void log(int* array, int size){
    for(int i = 0; i < size; i++){
        printf("Array index [%d] = %d (address: %p)\n",i, *(array + i), (array+i));
    }
}
int main() {
int array[] = {1, 2, 3, 4, 5};
int size = sizeof(array)/sizeof(array[0]); log(array, size);
return 0;
}
