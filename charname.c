#include <stdio.h>
 int lengthOf(const char* str);  

 int main(){
char name[50];
printf("Enter your name: ");
scanf("%49[^\n]", name);
int size = lengthOf(name);
printf("Your name has %d characters\n", size);

return 0;
 }