#include <stdio.h>
#include <string.h>

typedef struct Times{
    int hours;
    int minutes;
    int seconds;
} time;   
typedef struct Attendance{
    char name[50];
    time t;
} Attendance;

//Compare time function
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
 
//Return the latest time
Attendance getLatest(Attendance attendances[5], int size) {
    Attendance latest = attendances[0];
    for (int i = 1; i < size; i++) {
        if (compareTime(attendances[i].t, latest.t) > 0) {
            latest = attendances[i];
        }
    }
    return latest;
}

int main(){
   int size = 5;
   Attendance attendance[5];
   for(int i = 0; i < size; i++){
    printf("Enter the student's name:    ");
    scanf("%s", attendance[i].name);
    printf("Please enter the arrival time (hh: mm: ss): ");
    scanf("%d %d %d", &attendance[i].t.hours, &attendance[i].t.minutes, &attendance[i].t.seconds);
   }

   Attendance latest = getLatest(attendance, size);
   printf("The latest student is: %s\n", latest.name);
   printf("Arrival time: %02dh:%02dm:%02ds\n", latest.t.hours, latest.t.minutes, latest.t.seconds);
   return 0;
}
