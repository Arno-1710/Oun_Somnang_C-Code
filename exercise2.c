#include <stdio.h>

typedef struct {
    int hours;
    int minutes;
    int seconds;
} Time;

// Function to sum two times
Time sumTime(Time time1, Time time2) {
    Time result;
    int totalSeconds = (time1.hours + time2.hours) * 3600 +
                      (time1.minutes + time2.minutes) * 60 +
                      (time1.seconds + time2.seconds);
    
    result.hours = totalSeconds / 3600;
    totalSeconds %= 3600;
    result.minutes = totalSeconds / 60;
    result.seconds = totalSeconds % 60;
    
    return result;
}

// Function to compare two times
int compareTime(Time time1, Time time2) {
    int total1 = time1.hours * 3600 + time1.minutes * 60 + time1.seconds;
    int total2 = time2.hours * 3600 + time2.minutes * 60 + time2.seconds;
    
    if (total1 > total2) return 1;
    if (total1 < total2) return -1;
    return 0;
}

// Function to print a time in hh:mm:ss format
void printTime(Time t) {
    printf("%02d:%02d:%02d", t.hours, t.minutes, t.seconds);
}

int main() {
    // Create two time variables
    Time time1 = {1, 45, 0};
    Time time2 = {1, 30, 0};
    
    // Print the times
    printf("Time 1: ");
    printTime(time1);
    printf("\nTime 2: ");
    printTime(time2);
    
    // Calculate and print the sum
    Time sum = sumTime(time1, time2);
    printf("\nSum of times: ");
    printTime(sum);
    
    // Compare and print the result
    int comparison = compareTime(time1, time2);
    printf("\nComparison result: ");
    if (comparison == 1) {
        printf("Time 1 is greater than Time 2");
    } else if (comparison == -1) {
        printf("Time 2 is greater than Time 1");
    } else {
        printf("Both times are equal");
    }
    
    return 0;
}