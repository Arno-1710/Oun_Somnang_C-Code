#include <stdio.h>
int main(){
    char src[]  = {'h', 'e', 'l', 'l', 'o'};
char dest[5];
char i;
char* ps = src;
char* pd = dest;

for (i = 0; i < 5; i = i + 1) {
	*(pd + i) = *(ps + i) + 1;
}

}