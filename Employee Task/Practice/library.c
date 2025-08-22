#include <stdio.h>

// Function to calculate string length
int getLength(char str[]) {
    int length = 0;
    // Loop until the null terminator '\0' is found
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

int main() {
    char sentence[] = "Hi I am from Group6";
    int length = getLength(sentence);

    printf("Length of sentence = %d", length);
    return 0;
}