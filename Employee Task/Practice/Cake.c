#include <stdio.h>
//Fucntion to make a cake

void cake(char flavor[], int chocolate){
    printf("Making a %s cake with %d chocolate layers.\n", flavor, chocolate); 
}
int main(){
        cake("vanilla", 3);
        cake("chocolate", 5);
        cake("cheese", 2);
        return 0;
    }