#include <stdio.h>
#include <string.h>

typedef struct {
    char brand[50];
    char color[50];
    float size;
} Shoes;

int main(void) {
    Shoes reakShoes;
    strcpy(reakShoes.brand, "Nike SB Dunk Low Travis Scott");
    strcpy(reakShoes.color, "Olive");
    reakShoes.size = 43.5;

    Shoes smeyShoes = {"Onitsuka Tiger", "Black", 42.5};

    printf("Reak's \nShoes Brand: %s\nShoes Color: %s\nShoes Size: %.1f\n", reakShoes.brand, reakShoes.color, reakShoes.size);
    printf("Smey's \nShoes Brand: %s\nShoes Color: %s\nShoes Size: %.1f\n", smeyShoes.brand, smeyShoes.color, smeyShoes.size);

    return 0;
}
