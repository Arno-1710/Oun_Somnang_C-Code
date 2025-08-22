#include <stdio.h>
#include <string.h>

int lengthOf(const char* str) {
    int count = 0;
    while (str[count] != '\0') {  // Loop until null terminator
        count++;
    }
    return count;
}

int main(){
    char name[100];
    
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin); //Read the line of the input
    
   // This will remove the line of the name extra input
    int i = 0;
    while (name[i] != '\0') {
        if (name[i] == '\n') {
            name[i] = '\0';
            break;
        }
        i++;
    }
    
    int size = lengthOf(name);  // This for matching the input name
    printf("Your name has %d characters\n", size);  // The ouput is according to the size given
    return 0;


}