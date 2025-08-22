#include <stdio.h>
#include <stdlib.h>

int main(){
    int numRatings;
    int* ratings = NULL;
    // Ask the user for the number of ratings
    printf("Please enter the number of ratings: ");
    scanf("%d", &numRatings);

    if(numRatings <= 0){
        printf("Invalid number of ratings. Exiting.\n");
        return 1;
    }

    ratings = malloc(numRatings * sizeof(int));

    //Alocate memory for the ratings
    if(ratings == NULL){
        printf("The memory allocation failed. Exiting.\n");
        return 1;
    }    

    //Get the ratings from the user
    for(int i = 0; i < numRatings; i++){
        printf("Enter the rating #%d (1-10): ", i + 1);
        scanf("%d", &ratings[i]);
        // Validate the rating
        while(ratings[i] < 1 || ratings[i] > 10){
            printf("Invalid rating. Please enter a rating between 1-10: ");
            scanf("%d", &ratings[i]);
        }
    }
    //Display all the ratings
    printf("\n Ratings \n");
    for(int i = 0; i < numRatings; i++){
        printf("Rating #%d: %d\n", i + 1, ratings[i]);
    }

    printf("Ratings entered: ");
    for(int i = 0; i < numRatings; i++){
        printf("%d ", ratings[i]);
    }
    printf("\n");

    //Free the allocated memory
    free(ratings);
    ratings = NULL; // Set pointer to NULL after freeing
    return 0;
}    



