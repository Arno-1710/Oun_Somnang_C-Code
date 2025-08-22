#include <stdio.h>
int main(){
    int a = 42;
    int b = 10;
    int* p = &a;
    int* q = &b;

    p = &b;
    *q = a + *q;
    return 0;
}

