#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int id;
    float scores[5];

}Student;

// Get the average score
double averageScore(Student s){
    float sumPoints = 0;
    for (int i = 0; i < 5; i++){
        sumPoints += s.scores[i];
    }
    return sumPoints/5;
}

//Student Information
void printInformation(Student s){
printf("Name: %s\n", s.name);
printf("ID: %d\n", s.id);
printf("Scores: ");

    for (int i = 0; i < 5; i++){
    printf("%.1f ", s.scores[i]);
    }
    printf("\nAverageScore: %.2f\n", averageScore(s));

}

//Show Student's Information

int main(){
    Student viseth = { "Viseth", 110032, {80.5, 90.6, 99.8, 80, 80.5}};
    Student sousdey = {"Sousdey", 110033, {100, 99.5, 60.5, 50.5, 70}};

    // Print the Student Information
    printf("***** Student Information *****\n");
    printInformation(viseth);
    printf("\n");
    printInformation(sousdey);
    
    return 0;
    }

    

    
