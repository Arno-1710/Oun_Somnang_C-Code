#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char stock[50];
    float price;
    int quantity;
} Stock;

void remove_newline(char* str){
    int i = 0;
    while (str[i] != '\0'){
        if (str[i] == '\n'){
            str[i] = '\0';
            break;
        }
        i++;
    }
}

void addItem(Stock** inventory, int* size, int* capacity){
    if (*size == *capacity){
        int newCapacity = (*capacity) + 2;
        Stock* temp = (Stock*) realloc(*inventory, newCapacity * sizeof(Stock));
        if (temp == NULL){
            printf("Failed to resize!\n");
            return;
        }
        *inventory = temp;
        *capacity = newCapacity;
        printf("--> Inventory resized to %d\n", *capacity);
    }

    printf("\n==========[ Adding New Stock ]==========\n");

    Stock* newStock = &(*inventory)[*size];

    printf("Enter stock name: ");
    fgets(newStock->stock, sizeof(newStock->stock), stdin);
    remove_newline(newStock->stock);

    printf("Enter item name: ");
    fgets(newStock->name, sizeof(newStock->name), stdin);
    remove_newline(newStock->name);

    printf("Enter Price: ");
    scanf("%f", &newStock->price);

    printf("Enter quantity: ");
    scanf("%d", &newStock->quantity);
    getchar();

    (*size)++;
    printf("Stock added successfully!\n");

}

void viewInventory(Stock* inventory, int size){
    if (size == 0){
        printf("\nInventory is empty!\n");
        return;
    }
    printf("\n==========[ Inventory List ]==========\n");
    printf("+----+----------------------+----------------------+---------+----------+\n");
    printf("| Nº | Stock Name           | Item Name            | Price   | Quantity |\n");
    printf("+----+----------------------+----------------------+---------+----------+\n");
    
    for (int i = 0; i < size; i++){
        printf("| %-2d | %-20s | %-20s | $%-6.2f | %-8d |\n",
            i+1, inventory[i].stock,
            inventory[i].name, inventory[i].price,
            inventory[i].quantity);
    }
    printf("+----+----------------------+----------------------+---------+----------+\n");
}

void searchItem(Stock* inventory, int size){
    printf("\n==========[ Searching Stock ]==========\n");
    char keyWord[50];
    printf("Enter stock name to search: ");
    fgets(keyWord, sizeof(keyWord), stdin);
    remove_newline(keyWord);

    int found = 0;
    for (int i = 0; i < size; i++){
        if (strcmp(inventory[i].stock, keyWord) == 0){
            printf("--> Found: <--\n");
            printf("Stock Name: %s\n", inventory[i].stock);
            printf("Item Name: %s\n", inventory[i].name);
            printf("Price: $%.2f\n", inventory[i].price);
            printf("Quantity: %d\n", inventory[i].quantity);

            found = 1;
            break;
        }
    }

    if (!found){
        printf("Stock not found!\n");
    }
}

int main(){
    int size = 0;
    int capacity = 2;

    Stock* inventory = (Stock*) malloc(capacity * sizeof(Stock));
    if (inventory == NULL){
        printf("Memory allocation failed!\n");
        return 1;
    }

    int choice;
    do{
        printf("\n#==========[ Stock Inventory System ]==========#\n");
        printf("1. Add stock\n");
        printf("2. View inventory\n");
        printf("3. Search stock\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                addItem(&inventory, &size, &capacity);
                break;
            case 2:
                viewInventory(inventory, size);
                break;
            case 3:
                searchItem(inventory, size);
                break;
            case 4:
                printf("--> Thanks for using this Stock Inventory System.\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }

    } while (choice != 4);

    free(inventory);
    return 0;
}
