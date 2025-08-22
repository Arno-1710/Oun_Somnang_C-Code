#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    int age;
} Person;

int main() {
    Person* p = malloc(sizeof(Person));
    if(p== NULL){
        return 1; // Check for malloc failure
    }
    p->name = malloc(100);
    strcpy(p->name, "Alice");
    if(p->name == NULL){
        free(p); // Free the Person structure before returning
        return 1; // Check for malloc failure
    }
    free(p->name); // Free the buffer allocated for name
    free(p);  // Free the Person structure itself
    return 0;
}

