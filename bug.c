#include<stdio.h>

void swap(int* x, int* y){ 
int temp = *x;
*x = *y;
*y = temp;
}
int main(){ int x = 10; int y = 20;

printf("Before the swap: \n");
printf("X = %d	 (address %p)\n", x, &x); printf("Y = %d	(address %p)\n\n", y, &y);

printf("After the swap: \n"); swap(&x, &y);
printf("X = %d	 (address %p)\n", x, &x); printf("Y = %d	(address %p)\n", y, &y);

return 0;
}
