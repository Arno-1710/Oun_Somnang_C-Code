#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int* items;           // The list of items
  int size;			// How many items are currently in the list of items
  int capacity;		// What is the space allocated for the list of items
} List;

//Function to add new item auto to the list
void addToList(List *theList, int item){
    //Check if the list is full
    if(theList->size == theList->capacity) {
        // If full, double the capacity
        theList->capacity = (theList->capacity == 0) ? 1 : theList->capacity * 2;
        int *newItems = realloc(theList->items, theList->capacity * sizeof(int));
        if(newItems == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        theList->items = newItems;
    }
    //Add the new item to the list
    theList->items[theList->size] = item;
}

int main(){
// Create a list and start with enough space for 2 items
List myList;
myList.size = 0;
myList.capacity = 2;
myList.items = malloc(myList.capacity * sizeof(int));

    // Find out if memory allocation was successful
    if (myList.items == NULL) {
        printf("Memory allocation failed");
        return 1; // Exit the program with an error code
    }
    // Add 5 items to the list
    for (int i = 0; i < 5; i++) {
        addToList(&myList, (i + 1) * 10);
        myList.size++; // Increment the size after adding an item
    }

    // Display the contents of the list
    printf("Final list content:");
    for (int j = 0; j < myList.size; j++) {
        printf("%d ", myList.items[j]);
    }

    // Free the memory when it is no longer needed
    free(myList.items);
    myList.items = NULL;

    return 0;
}
