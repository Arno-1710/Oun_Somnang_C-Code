#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_EMPLOYEE 35
#define MAX_TASK 50

typedef struct {
    int id;         // Unique Employee ID
    char name[50];
    char position[30];
    char birth[20];
    char gender[5];
}Employee;

typedef struct{
    int task_id;         // Unique Task ID
    int employee_id;// ID of the employee asssigned to this task
    char description[100];
    char date[30];
    char time[10];
    char deadline[30];
    int time_spent_day;
    int time_spent_hour;
    int time_spent_minute;
    int complete;   // Task completion status
    char complete_at[25]; // Timestamp of when task was completed
} Task;

// Function Declaration
void addEmployee(Employee emp[], int* empCount);
void assignTask(Task tasks[], int* tasksCount, Employee emp[], int empCount);
void markTaskCompleted(Task tasks[], int taskCount);
void logTimeSpent(Task tasks[], int taskCount);
void viewEmp(Employee emp[], int empCount,Task tasks[], int taskCount);
void listEmployee(Employee emp[], int empCount);
void viewDashboard(Employee emp[], int empCount, Task tasks[], int taskCount);
void saveData(Employee emp[], int empCount, Task tasks[], int taskCount);
void loadData(Employee emp[], int* empCount, Task tasks[], int* taskCount);
void saveDataCSV(Employee emp[], int empCount, Task tasks[], int taskCount);

// Remove newline after use fgets()
void remove_newline(char* str){
    int i = 0;
    while (str[i] != '\0'){
        if(str[i] == '\n'){
            str[i] = '\0';
            break;
        }
        i++;
    }
}

// Adds a new employyee to the system
void addEmployee(Employee emp[], int* empCount){
    if(*empCount >= MAX_EMPLOYEE){
        printf("The employees are full! Cannot add more.\n");
        return;
    }

    printf("\n===[ Register Employee ]===\n");

    printf("Enter Employee Name: ");
    fgets(emp[*empCount].name, sizeof(emp[*empCount].name), stdin);
    remove_newline(emp[*empCount].name);

    printf("Enter Employee Date of Birth: ");
    fgets(emp[*empCount].birth, sizeof(emp[*empCount].birth), stdin);
    remove_newline(emp[*empCount].birth);

    printf("Enter Employee Gender: ");
    fgets(emp[*empCount].gender, sizeof(emp[*empCount].gender), stdin);
    remove_newline(emp[*empCount].gender);

    printf("Enter Employee ID: ");
    scanf("%d", &emp[*empCount].id);
    getchar();

    printf("Enter Employee Position: ");
    fgets(emp[*empCount].position, sizeof(emp[*empCount].position), stdin);
    remove_newline(emp[*empCount].position);

    printf("Employee Name: <%s> add successfully!\n", emp[*empCount].name);
    (*empCount)++;
}

// Create a new task and assign it to specific employee:
void assignTask(Task tasks[], int* tasksCount, Employee emp[], int empCount){
    if(*tasksCount >= MAX_TASK){
        printf("Task limit reached. Cannot assign more tasks.\n");
        return;
    }

    printf("\n==========[ Set Task for Employee ]==========\n");

    int empId;
    printf("Enter Employee ID to assign task: ");
    scanf("%d", &empId);
    getchar(); // Clear buffer before fgets

    // Check if employee exists
    int empFound = 0;
    for (int i = 0; i < empCount; i++){
        if(emp[i].id == empId){
            empFound = 1;
            break;
        }
    }
    if(!empFound){
        printf("Employee with ID %d not found. Cannot assign task.\n", empId);
        return;
    }

    Task t;
    t.task_id = (*tasksCount) + 1; // Incremental task ID to each new task being create
    t.employee_id = empId;

    printf("Enter assign date (DD/MM/YYYY): ");
    fgets(t.date, sizeof(t.date), stdin);
    remove_newline(t.date);

    printf("Enter task description: ");
    fgets(t.description, sizeof(t.description), stdin);
    remove_newline(t.description);

    printf("Enter task deadline (DD/MM/YYYY): ");
    fgets(t.deadline, sizeof(t.deadline), stdin);
    remove_newline(t.deadline);

    printf("Enter time (HH/MM): ");
    fgets(t.time, sizeof(t.time), stdin);
    remove_newline(t.time);

    t.complete = 0;     // Not complete
    t.time_spent_day = 0;
    t.time_spent_hour = 0;
    t.time_spent_minute = 0;

    strcpy(t.complete_at, ""); // No completion timestamp
    
    // Save Task
    tasks[(*tasksCount)++] = t;

    printf("Task assign successfully with Task ID: %d to Employee ID: %d\n", t.task_id, t.employee_id);
}

// Allow the user to mark a specific task and record the completion date/time
void markTaskCompleted(Task tasks[], int taskCount){

    printf("\n==========[ Update Task Status ]==========\n");

    int id;
    char confirm;
    printf("Enter Task ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++){
        if(tasks[i].task_id == id){
            if(tasks[i].complete){
                printf("Task is already marked as completed.\n");
                return;
            }
            // Check if overdue before marking coomplete
            int day, month, year;
            sscanf(tasks[i].deadline, "%d/%d/%d", &day, &month, &year);
            time_t now = time(NULL);
            struct tm* currentTime = localtime(&now);

            int currentDay = currentTime->tm_mday;
            int currentMonth = currentTime->tm_mon + 1;
            int currentYear = currentTime->tm_year +  1900;

            int overdue = 0;
            if(year < currentYear)
            printf("Do you want to mark this task as completed? (y/n): ");
            getchar();
            scanf("%c", &confirm);

            if(confirm == 'y' || confirm == 'Y'){
                tasks[i].complete = 1;

                // Save current time as completed_at
                time_t now = time(NULL);
                struct tm* t = localtime(&now);
                strftime(tasks[i].complete_at, sizeof(tasks[i].complete_at), "%d-%m-%Y %H:%M", t);

                char friendlyTime[100];
                strftime(friendlyTime, sizeof(friendlyTime), "%d-%m-%y  at %I:%M %p", t);
                printf("Task ID: %d marked as completed on %s\n", id, friendlyTime);                
            }
            else{
                printf("Task ID: %d  remains incomplete.\n", id);
            }
            return;
        }
    }
    printf("Task with ID: %d not found.\n", id);
}

// Idetify the employee how much time was spent on their task
void logTimeSpent(Task tasks[], int taskCount){
    printf("\n==========[ Time Tracker ]==========\n");
    int id, day, hour, minute;
    printf("Enter Task  ID to log time: ");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++){
        if(tasks[i].task_id == id){
            printf("Enter time spent on this task:\n");
            printf("Days: ");
            scanf("%d", &day);
            printf("Hours: ");
            scanf("%d", &hour);
            printf("Minutes: ");
            scanf("%d", &minute);

            if(day < 0 || hour < 0 || hour >= 24 || minute < 0 || minute >= 60){
                printf("Invalid time entered. Please try again.\n");
                return;
            }

            tasks[i].time_spent_day = day;
            tasks[i].time_spent_hour = hour;
            tasks[i].time_spent_minute = minute;

            printf("Time logged: %d day(s) %d hours(s) %d minute(s) for Task ID: %d\n", day, hour, minute, id);
        }
    }
    printf("Task with ID: %d not found.\n", id);
}

// Display a summary of tasks assigned to a specific employee by their ID
void viewEmp(Employee emp[], int empCount,Task tasks[], int taskCount){

    int searchId = 0;
    int empIndex = -1;
    printf("Enter Employee ID to view task summary: ");
    scanf("%d", &searchId);

    // Find Employee
    for (int i = 0; i < empCount; i++){
        if(emp[i].id == searchId){
            empIndex = i;
            break;
        }
    }

    if (empIndex == -1){
        printf("Employee with ID %d not found.\n", searchId);
        return;
    }

    int completedCount = 0, pending = 0;
    for (int i = 0; i < taskCount; i++){
        if(tasks[i].employee_id  == searchId){
            if(tasks[i].complete){
                completedCount++;
            }
            else{
                pending++;
            }
        }
    }

    printf("\n===[ Employee Task Status ]===\n");
    printf("Name: %s\n", emp[empIndex].name);
    printf("Age: %s\n", emp[empIndex].birth);
    printf("Gender: %s", emp[empIndex].gender);
    printf("Tasks Completed: %d\n", completedCount);
    printf("Tasks Pending: %d\n", pending);
}

// Display all employee with their information
void listEmployee(Employee emp[], int empCount){
    printf("\n=====[ Employee Overview ]=====\n");
    // Table header
    printf("+------------+----------------------+------------+------------------+----------------------+\n");
    printf("| %-10s | %-20s | %-10s | %-16s | %-20s |\n", "ID", "Name", "Gender", "Date of Birth", "Position");
    printf("+------------+----------------------+------------+------------------+----------------------+\n");
    // Table rows
    for (int i = 0; i < empCount; i++){
            printf("| %-10d | %-20s | %-10s | %-16s | %-20s |\n", emp[i].id, emp[i].name, emp[i].gender, emp[i].birth, emp[i].position);
    }

    // Table footer
    printf("+------------+----------------------+------------+------------------+----------------------+\n");
}

// Display a summarized of all employee and tasks in the system
void viewDashboard(Employee emp[], int empCount, Task tasks[], int taskCount){

    printf("#==========[ EPLOYEE TASK DASHBOARD ]==========#\n");
    printf("+------------+----------------------+----------------------+------------------+----------------------+------------------+\n");
    printf("| %-10s      | %-20s                | %-20s                | %-16s            | %-20s                | %-16s            |\n", "ID", "Name", "Task", "Time Assigned", "Deadline", "Status");
    printf("+------------+----------------------+----------------------+------------------+----------------------+------------------+\n");
    printf("| %-10s      | %-20s                | %-20s                | %-16s            | %-20s                | %-16s            |\n", " ", " ", " ", " ", " ", " ");

    for (int i = 0; i < taskCount; i++){
        char empName[50] = "Unknown"; // Set as default name
        int empId = tasks[i].employee_id;

        // Find employee name by employee ID
        for (int j = 0; j < empCount; j++){
            if (emp[j].id == empId){
                strcpy(empName, emp[j].name);
                break;
            }
        }
        // Determine task status
        char status[20];
        if(tasks[i].complete == 1){
            strcpy(status, "Completed");
        }else{
            strcpy(status, "In Progress");
        }
        // Table rows
        printf("| %-10d | %-20s | %-20s | %-16s | %-20s | %-16s |\n",empId, empName, tasks[i].description, tasks[i].date, tasks[i].deadline, status);
    }
    printf("+------------+---------------------------+------------------+\n");
}
//Save the data to file
void saveData(Employee emp[], int empCount, Task tasks[], int taskCount){
    FILE *file = fopen("employee_tasks.txt", "w");
    if(file == NULL){
        printf("Error opening file for saving data.\n");
        return;
    }

    fprintf(file, "Employee Count: %d\n", empCount);
    for (int i = 0; i < empCount; i++){
        fprintf(file, "ID: %d, Name: %s, Position: %s, Birth: %s, Gender: %s\n", emp[i].id, emp[i].name, emp[i].position, emp[i].birth, emp[i].gender);
//Load the data from file
    }
    fprintf(file, "Task Count: %d\n", taskCount);
    for (int i = 0; i < taskCount; i++){
        fprintf(file, "Task ID: %d, Employee ID: %d, Description: %s, Date: %s, Time: %s, Deadline: %s, Time Spent: %d days %d hours %d minutes, Complete: %d, Completed At: %s\n",
                tasks[i].task_id, tasks[i].employee_id, tasks[i].description, tasks[i].date, tasks[i].time,
                tasks[i].deadline, tasks[i].time_spent_day, tasks[i].time_spent_hour,
                tasks[i].time_spent_minute, tasks[i].complete, tasks[i].complete_at);
    }

    fclose(file);
    printf("Data saved successfully.\n");
}


//Save the data to csv file
void saveDataCSV(Employee emp[], int empCount, Task tasks[], int taskCount){
    FILE *fileno = fopen("employee_tasks.csv", "w");
    if(fileno ==NULL){
        printf("Error occur opening this file.\n");
            return;

    }
    // You can implement CSV writing logic here
    fclose(fileno);
}

int main(){
    char ownername[100];
    printf("+++++  Welcome to O.S Group Employee Task Management  +++++ \n");
    printf("Enter system owner's name: ");
    fgets(ownername, sizeof(ownername), stdin);
    ownername[strcspn(ownername, "\n")] = 0; // Remove newline character
    
    Employee emp[MAX_EMPLOYEE];
    Task tasks[MAX_TASK];
    int empCount = 0, taskCount = 0;
    loadData(emp, &empCount, tasks, &taskCount);
    int choice;
    do{
        printf("\n#==== %s's Employee Task Management System ====#\n", ownername);
        printf("1. Add Employee\n 2. Assign Task\n 3. Mark Task Completed\n 4. Log Time Spent\n 5. View Employee Task Summary\n 6. List Employees\n 7. View Dashboard\n 8. Save Data\n 9. Load Data\n 10. Save Data to CSV\n 0. Exit\n");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from the input buffer
        
        switch (choice){
            case 1: addEmployee(emp, &empCount); break;
            case 2: assignTask(tasks, &taskCount, emp, empCount); break;
            case 3: markTaskCompleted(tasks, taskCount); break;
            case 4: logTimeSpent(tasks, taskCount); break;
            case 5: viewEmp(emp, empCount, tasks, taskCount); break;
            case 6: listEmployee(emp, empCount); break;
            case 7: viewDashboard(emp, empCount, tasks, taskCount); break;
            case 8: saveData(emp, empCount, tasks, taskCount); break;   
            case 9: loadData(emp, &empCount, tasks, &taskCount); break;
            case 10: saveDataCSV(emp, empCount, tasks, taskCount); break;
            case 0: printf("Exiting the system...\n Goodbye!\n"); break;
            default: printf("Invalid choice. Please choose again[0n-10].\n"); break;
  
        }
    }while(choice != 0);
    return 0;
}
