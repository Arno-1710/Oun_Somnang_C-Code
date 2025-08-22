#include <stdio.h>

struct Book{
    char title[50];
    char author[50];
    float price;
};

int main(){
    //Create Variable of type Books
    struct Book book;
    printf("Enter the book title: ");
    fgets(book.title, sizeof(book.title), stdin);
    printf("Enter the book author: ");
    fgets(book.author, sizeof(book.author), stdin);
    printf("Enter the book price: ");
    scanf("%f", &book.price);

    //Show the book information
    printf("===[ Book Information ]===\n");
    printf("Title: %s", book.title);
    printf("Author: %s", book.author);
    printf("Price: $%.2f\n", book.price);
    printf("============[````]=============\n");
    return 0;
}