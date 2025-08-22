#include <stdio.h>
#include <stdbool.h>

int main(){
    
int numbers[6] = {1, 2, 3, 4, 5, 6};
bool only3 = true;
int index =  0;

while (index < 6 && only3);
if (numbers[index] != 3){
    only3 = false;
    index ++;
}

if(only3){
    printf("The elements are 3\n");
}else{
    printf("Not all the elemnents are 3\n");
}
return 0;
}

