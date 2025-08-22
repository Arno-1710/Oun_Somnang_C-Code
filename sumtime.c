#include <stdio.h>
#include <ctype.h>

typedef struct Times{
    int hours;
    int minutes;
    int seconds;
} time;

// Function Declaration 
void inputData(time* t1, time* t2);
time sumTime(time t1, time t2); 
int compareTime(time t1, time t2);
void display(time t1, time t2);

void inputData(time* t1, time* t2){
    printf("\nInput the first time (hours : minutes : seconds): "); 
    scanf("%d %d %d", &t1->hours, &t1->minutes, &t1->seconds);
    printf("Input the second time (hours : minutes : seconds): ");
    scanf("%d %d %d", &t2->hours, &t2->minutes, &t2->seconds);
}
time sumTime(time t1, time t2){
    time sum;
    
    sum.seconds = (t1.seconds + t2.seconds);
    sum.minutes = (t1.minutes + t2.minutes + sum.seconds/60);
    sum.hours = (t1.hours + t2.hours + sum.minutes/60);
    
    sum.seconds %= 60;
    sum.minutes %= 60;
    
    return sum;
}
int compareTime(time t1, time t2){
    if(t1.hours != t2.hours){
        return (t1.hours > t2.hours) ? 1 : -1;
    }
    else if(t1.minutes != t2.minutes){
        return (t1.minutes > t2.minutes) ? 1 : -1;
    }
    else if(t1.seconds != t2.seconds){
        return (t1.seconds > t2.seconds) ? 1 : -1;
    }
    return 0;
}
void display(time t1, time t2){
    time sum = sumTime(t1, t2);
    printf("\nResult sum of 2 times: %02dh:%02dm:%02ds\n", sum.hours, sum.minutes, sum.seconds);
    int compare = compareTime(t1, t2);
    if(compare == -1){
        printf("Time1: %02dh:%02dm:%02ds < Time2: %02dh:%02dm:%02ds\n", t1.hours,t1.minutes,t1.seconds,t2.hours,t2.minutes,t2.seconds);
    }
    if(compare == 1){
         printf("Time1: %02dh:%02dm:%02ds > Time2: %02dh:%02dm:%02ds\n", t1.hours,t1.minutes,t1.seconds,t2.hours,t2.minutes,t2.seconds);
    }
    if(compare == 0){
         printf("Time1: %02dh:%02dm:%02ds = Time2: %02dh:%02dm:%02ds\n", t1.hours,t1.minutes,t1.seconds,t2.hours,t2.minutes,t2.seconds);
    }
}
int main(){
    time t1, t2;
    
    inputData(&t1, &t2);
    display(t1, t2);
    
    return 0;
}
