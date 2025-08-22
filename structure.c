#include <stdio.h>
#include <string.h>

typedef struct Student{
    char Studentname[50];
    int age;
    float weight;
}Student;

int main(void){
    Student s1 = { "Arno", 20, 68.5f };
    Student s2 = {"David", 18, 60.5f};

    printf("******Student Information*****\n");
    printf("Student 1: %s, \nAge: %d, \nWeight: %.1f kg", s1.Studentname, s1.age, s1.weight);
    printf("\nStudent 2:  %s, \nAge: %d , \nWeight: %1.f kg", s2.Studentname, s2.age, s2.weight);
   
    return 0;


}