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
void saveDataCSV(Employee emp[], int empCount, Task tasks[], int taskCount);
void deleteEmployee(Employee emp[], int* empCount);
void loadData(Employee emp[], int* empCount, Task tasks[], int* taskCount);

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
int login(){
    char username[50], password[50];
    char *correctUsername = "OS Group";
    char *correctPassword = "cadt$2025";
    int maxAttempts = 3;
    int attempts = 0;
    printf("\033[1;36m==========[ Login ]==========\033[0m\n");
    while (attempts < maxAttempts) {
        printf("\033[1;36mEnter Username: \033[0m");
        fgets(username, sizeof(username), stdin);
        remove_newline(username);

        printf("\033[1;36mEnter Password: \033[0m");
        fgets(password, sizeof(password), stdin);
        remove_newline(password);

        if (strcmp(username, correctUsername) == 0 && strcmp(password, correctPassword) == 0) {
            printf("\033[1;32mLogin successful!\nWelcome!!, %s\033[0m\n", username);
            return 1; // Login successful
        } else {
            attempts++;
            printf("\033[1;31mInvalid username or password.  %d attempt(s) remainging. Please try again.\033[0m\n", maxAttempts - attempts);
            if (attempts >= maxAttempts) {
                printf("\033[1;31mMaximum attempts reached. Exiting...\033[0m\n");
                return 0; // Login failed
            }
        }
    }
    
}
// Check if an ID already exists in the employee array
int isIdExists(Employee emp[], int empCount, int id) {
    for (int i = 0; i < empCount; i++) {
        if (emp[i].id == id) {
            return 1; // ID exists
        }
    }
    return 0; // ID is unique
}

// Adds a new employyee to the system
void addEmployee(Employee emp[], int* empCount){
    if(*empCount >= MAX_EMPLOYEE){
        printf("\033[1;33mThe employees are full! Cannot add more.033[0m\n");
        return;
    }

    printf("\n\033[1;36m==========[ Register Employee ]==========\033[0m\n");

    int valid = 0;
    while (!valid) {
        printf("\033[1;94mEnter Employee Name: ");
        fgets(emp[*empCount].name, sizeof(emp[*empCount].name), stdin);
        remove_newline(emp[*empCount].name);

        valid = 1;
        for (int i = 0; emp[*empCount].name[i] != '\0'; i++) {
            char c = emp[*empCount].name[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
                valid = 0;
                printf("\033[1;91mInvalid name. Only letters and spaces are allowed.\033[0m\n");
                break;
            }
        }
    }

    int valid_birth = 0;
    while (!valid_birth) {
        printf("\033[1;94mEnter Employee Date of Birth (DD/MM/YYYY): \033[0m");
        fgets(emp[*empCount].birth, sizeof(emp[*empCount].birth), stdin);
        remove_newline(emp[*empCount].birth);

        int day, month, year;
        if (sscanf(emp[*empCount].birth, "%d/%d/%d", &day, &month, &year) != 3) {
            printf("\033[1;93mInvalid format. Please use DD/MM/YYYY.\033[0m\n");
            continue;
        }

        // Get current date
        time_t now = time(NULL);
        struct tm *tm_now = localtime(&now);
        int curr_year = tm_now->tm_year + 1900;
        int curr_month = tm_now->tm_mon + 1;
        int curr_day = tm_now->tm_mday;

        int age = curr_year - year;
        if (curr_month < month || (curr_month == month && curr_day < day)) {
            age--;
        }

        if (age < 18) {
            printf(" \033[1;95mEmployee must be at least 18 years old. Please enter a valid date of birth.\033[0m\n");
        } else {
            valid_birth = 1;
        }
    }

    int genderChoice = 0;
    do {
        printf("Select Employee Gender:\n");
        printf("1. \033[1;90mMale (m)\033[0m\n");
        printf("2. \033[1;90mFemale (f)\033[0m\n");
        printf("3. \033[1;90mOther (o)\033[0m\n");
        printf("Enter choice (1-3): ");
        scanf("%d", &genderChoice);
        getchar(); // Clear newline
        switch (genderChoice) {
            case 1:
                strcpy(emp[*empCount].gender, "m");
                break;
            case 2:
                strcpy(emp[*empCount].gender, "f");
                break;
            case 3:
                strcpy(emp[*empCount].gender, "o");
                break;
            default:
                printf("\033[1;91mInvalid choice. Please select 1, 2, or 3.\033[0m\n");
        }
    } while (genderChoice < 1 || genderChoice > 3);

    int id;
    int idValid = 0;
    while (!idValid) {
        printf("\033[1;94mEnter Employee ID: \033[0m");
        scanf("%d", &id);
        getchar();

        if (isIdExists(emp, *empCount, id)) {
            printf("\033[1;91mError: Employee ID %d already exists!\033[0m\n", id);
        } else {
            idValid = 1;
            emp[*empCount].id = id; // Only assign if ID is unique
        }
    }

    printf("\033[1;94mEnter Employee Position: \033[0m");
    fgets(emp[*empCount].position, sizeof(emp[*empCount].position), stdin);
    remove_newline(emp[*empCount].position);

    printf("\033[1;96mEmployee Name: \033[0m\033[1;97m<%s>\033[0m \033[1;96m add successfully! \033[0m\n", emp[*empCount].name);
    (*empCount)++;
}
//Delete an employee from the system

void deleteEmployee(Employee emp[], int* empCount){

    if(*empCount <=0){
        printf("\033[1;93mEmployee list is empty. Cannot delete.\033[0\n");
        return;
    }
    printf("\n\033[1;36m==========[ Delete Employee ]==========\033[0m\n");

    //Select employee to delete by ID
    int id;
    printf("\033[1;97mEnter Employee ID to delete: \033[0m");
    scanf("%d", &id);
    getchar(); // Clear buffer before fgets
    int found = 0;
    for (int i = 0; i < *empCount; i++){
        if(emp[i].id == id){
            found = 1;
            // Shift remaining employees to fill the gap
            for(int j = i; j < *empCount -1; j++){
                emp[j] = emp[j + 1];
            }
            (*empCount)--; // Decrease employee count
            printf("\033[1;93mEmployee with ID\033[0m \033[1;93m %d \033[0m \033[1;93mhas been deleted successfully.\033[0m\n", id);
        }
    }
    if(!found){
        printf("\033[1;91mEmployee with ID \033[0m\033[1;91m%d\033[0m\033[1;91m not found.\033[0m\n", id);
    }
}

// Create a new task and assign it to specific employee:
void assignTask(Task tasks[], int* tasksCount, Employee emp[], int empCount){
    if(*tasksCount >= MAX_TASK){
        printf("\033[1;93mTask limit reached. Cannot assign more tasks.\033[0m\n");
        return;
    }

    printf("\n\033[1;36m==========[ Set Task for Employee ]==========\033[0m\n");

    int empId;
    printf("\033[1;94mEnter Employee ID to assign task: ");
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
        printf("\033[1;91mEmployee with ID %d not found. Cannot assign task.\033[0m\n", empId);
        return;
    }

    Task t;
    t.task_id = (*tasksCount) + 1; // Incremental task ID to each new task being create
    t.employee_id = empId;

    printf("\033[1;93mEnter assign date (DD/MM/YYYY): \033[0m");
    fgets(t.date, sizeof(t.date), stdin);
    remove_newline(t.date);

    // Only letters allowed in task description
    int valid = 0;
    while (!valid) {
        printf("\033[1;94mEnter task description (letters and spaces only): \033[0m");
        fgets(t.description, sizeof(t.description), stdin);
        remove_newline(t.description);

        valid = 1;
        for (int i = 0; t.description[i] != '\0'; i++) {
            char c = t.description[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
                valid = 0;
                printf("\033[1;91mInvalid description. Only letters and spaces are allowed.\033[0m\n");
                break;
            }
        }
    }

    printf("\033[1;90mEnter task deadline (DD/MM/YYYY): \033[0m");
    fgets(t.deadline, sizeof(t.deadline), stdin);
    remove_newline(t.deadline);

    printf("\033[1;90mEnter time (HH/MM): \033[0m");
    fgets(t.time, sizeof(t.time), stdin);
    remove_newline(t.time);

    t.complete = 0;     // Not complete
    t.time_spent_day = 0;
    t.time_spent_hour = 0;
    t.time_spent_minute = 0;

    strcpy(t.complete_at, ""); // No completion timestamp
    
    // Save Task
    tasks[(*tasksCount)++] = t;

    printf("\033[1;32mTask assign successfully with Task ID: %d to Employee ID: %d\033[0m\n", t.task_id, t.employee_id);
}

// Allow the user to mark a specific task and record the completion date/time
void markTaskCompleted(Task tasks[], int taskCount){

    printf("\n\033[1;36m==========[ Update Task Status ]==========033[0m\n");

    int id;
    char confirm;
    printf("Enter Task ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++){
        if(tasks[i].task_id == id){
            if(tasks[i].complete){
                printf("\033[1;32mTask is already marked as completed.\033[0m\n");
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
            if(year < currentYear) overdue = 1;
            else if(year == currentYear && month < currentMonth) overdue = 1;
            else if(year == currentYear && month == currentMonth && day < currentDay) overdue = 1;
            if(overdue){
                printf("\033[1;31mTask deadline is overdue! Cannot mark as completed.\033[0m\n");
                printf("\033[1;35mTask deadline is %d/%d/%d, which is before the current date %d/%d/%d.\033[0m\n", day, month, year, currentDay, currentMonth, currentYear);
            }
            
            printf("\033[1;33mDo you want to mark this task as completed? (y/n): \033[0m");
            getchar();
            scanf("%c", &confirm);

            if(confirm == 'y' || confirm == 'Y'){
                tasks[i].complete = 1;

                // Save current time as completed_at
                strftime(tasks[i].complete_at, sizeof(tasks[i].complete_at), "%d-%m-%Y %H:%M", currentTime);

                char formatTime[100];
                strftime(formatTime, sizeof(formatTime), "%d-%m-%y  at %I:%M %p", currentTime);
                printf("\033[1;31mTask ID: %d marked as completed on %s\033[0m\n", id, formatTime);                
            }
            else{
                printf("\033[1;31mTask ID: %d  remains incomplete.\033[0m\n", id);
            }
            return;
        }
    }
    printf("\033[1;31mTask with ID: %d not found.\033[0m\n", id);
}

// Idetify the employee how much time was spent on their task
void logTimeSpent(Task tasks[], int taskCount){
    printf("\n\033[1;36m==========[ Time Tracker ]==========\033[0m\n");
    int id, day, hour, minute;
    printf("\033[1;33mEnter Task  ID to log time: \033[0m");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++){
        if(tasks[i].task_id == id){
            printf("\033[1;34mEnter time spent on this task:\033[0m\n");
            printf("\033[1;32mDays: \033[0m");
            scanf("%d", &day);
            printf("\033[1;32mHours: \033[0m");
            scanf("%d", &hour);
            printf("\033[1;32mMinutes: \033[0m");
            scanf("%d", &minute);

            if(day < 0 || hour < 0 || hour >= 24 || minute < 0 || minute >= 60){
                printf("\033[1;31mInvalid time entered. Please try again.\033[0m\n");
                return;
            }

            tasks[i].time_spent_day = day;
            tasks[i].time_spent_hour = hour;
            tasks[i].time_spent_minute = minute;

            printf("\033[1;32mTime logged: %d day(s) %d hour(s) %d minute(s) for Task ID: %d\033[0m\n", day, hour, minute, id);
            return;
        }
    }
    printf("\033[1;31mTask with ID: %d not found.\033[0m\n", id);
}

// Display a summary of tasks assigned to a specific employee by their ID
void viewEmp(Employee emp[], int empCount, Task tasks[], int taskCount) {
    int searchId = 0;
    int empIndex = -1;
    printf("\033[1;36mEnter Employee ID to view task summary: \033[0m");
    scanf("%d", &searchId);

    // Find Employee
    for (int i = 0; i < empCount; i++) {
        if (emp[i].id == searchId) {
            empIndex = i;
            break;
        }
    }

    if (empIndex == -1) {
        printf("\033[1;31mEmployee with ID %d not found.\033[0m\n", searchId);
        return;
    }

    int completedCount = 0, pending = 0;
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].employee_id == searchId) {
            if (tasks[i].complete) {
                completedCount++;
            } else {
                pending++;
            }
        }
    }

    printf("\n\033[1;34m===[ Employee Task Status ]===\033[0m\n");
    printf("\033[1;33mName: \033[0m\033[1;32m%s\033[0m\n", emp[empIndex].name);
    printf("\033[1;33mDate of Birth: \033[0m\033[1;36m%s\033[0m\n", emp[empIndex].birth);
    printf("\033[1;33mGender: \033[0m\033[1;35m%s\033[0m\n", emp[empIndex].gender);
    printf("\033[1;32mTasks Completed: %d\033[0m\n", completedCount);
    printf("\033[1;33mTasks Pending: %d\033[0m\n", pending);
}

// Display all employee with their information
void listEmployee(Employee emp[], int empCount){
    printf("\n==========[ Employee Overview ]==========\n");
    // Table header
    printf("\033[1;34m+------------+----------------------+------------+------------------+----------------------+\033[0m\n");
    printf("\033[1;33m| %-10s | %-20s | %-10s | %-16s | %-20s |\033[0m\n", "ID", "Name", "Gender", "Date of Birth", "Position");
    printf("\033[1;34m+------------+----------------------+------------+------------------+----------------------+\033[0m\n");
    // Table rows
    for (int i = 0; i < empCount; i++){
        printf("| \033[1;36m%-10d\033[0m | \033[1;32m%-20s\033[0m | \033[1;35m%-10s\033[0m | \033[1;36m%-16s\033[0m | \033[1;34m%-20s\033[0m |\n",
            emp[i].id, emp[i].name, emp[i].gender, emp[i].birth, emp[i].position);
    }

    // Table footer
    printf("\033[1;34m+------------+----------------------+------------+------------------+----------------------+\033[0m\n");
}

// Display a summarized of all employee and tasks in the system
void viewDashboard(Employee emp[], int empCount, Task tasks[], int taskCount){
    printf("\033[1;36m#==========[ EMPLOYEE TASK DASHBOARD ]==========#\033[0m\n");
    printf("\033[1;34m+------------+----------------------+--------------------------+------------------+----------------------+------------------+\033[0m\n");
    printf("\033[1;33m| %-10s | %-20s | %-24s | %-16s | %-20s | %-16s |\033[0m\n", 
        "ID", "Name", "Task", "Time Assigned", "Deadline", "Status");
    printf("\033[1;34m+------------+----------------------+--------------------------+------------------+----------------------+------------------+\033[0m\n");

    for (int i = 0; i < taskCount; i++){
        char empName[50] = "Unknown";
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
        // Color for status: green for completed, yellow for in progress
        char *statusColor;
        if (tasks[i].complete == 1) {
            statusColor = "\033[1;32m"; // Green
        } else {
            statusColor = "\033[1;33m"; // Yellow
        }
        printf("| %-10d | %-20s | %-24s | %-16s | %-20s | %s%-16s\033[0m |\n",
            empId, empName, tasks[i].description, tasks[i].date, tasks[i].deadline, statusColor, status);
        }
        printf("+------------+----------------------+--------------------------+------------------+----------------------+------------------+\n");
}
//Save the data to file
void saveData(Employee emp[], int empCount, Task tasks[], int taskCount){
    FILE *file = fopen("employee_tasks.txt", "w");
    if(file == NULL){
        printf("\033[1;31mError opening file for saving data.\033[0m\n");
        return;
    }

    // Save employees
    fprintf(file, "%d\n", empCount);
    for (int i = 0; i < empCount; i++){
        fprintf(file, "%d\n%s\n%s\n%s\n%s\n",
            emp[i].id, emp[i].name, emp[i].position, emp[i].birth, emp[i].gender);
    }

    // Save tasks
    fprintf(file, "%d\n", taskCount);
    for (int i = 0; i < taskCount; i++){
        fprintf(file, "%d\n%d\n%s\n%s\n%s\n%s\n%d\n%d\n%d\n%d\n%s\n",
            tasks[i].task_id, tasks[i].employee_id, tasks[i].description, tasks[i].date, tasks[i].time,
            tasks[i].deadline, tasks[i].time_spent_day, tasks[i].time_spent_hour,
            tasks[i].time_spent_minute, tasks[i].complete, tasks[i].complete_at);
    }

    fclose(file);
    printf("\033[1;32mData saved successfully.\033[0m\n");
}

void saveDataCSV(Employee emp[], int empCount, Task tasks[], int taskCount){
    FILE *fileno = fopen("employee_tasks.csv", "w");
    if(fileno ==NULL){
        printf("\033[1;31mError occur opening this file.\033[0m\n");
            return;

    }
    // Implement CSV 
    fclose(fileno);
}
// Simple loadData implementation
void loadData(Employee emp[], int* empCount, Task tasks[], int* taskCount) {
    FILE *file = fopen("employee_tasks.txt", "r");
    if(file == NULL){
        printf("\033[1;33mNo saved data found. Starting fresh.\033[0m\n");
        *empCount = 0;
        *taskCount = 0;
        return;
    }

    // Load employees
    fscanf(file, "%d\n", empCount);
    for (int i = 0; i < *empCount; i++){
        fscanf(file, "%d\n", &emp[i].id);
        fgets(emp[i].name, sizeof(emp[i].name), file); emp[i].name[strcspn(emp[i].name, "\n")] = 0;
        fgets(emp[i].position, sizeof(emp[i].position), file); emp[i].position[strcspn(emp[i].position, "\n")] = 0;
        fgets(emp[i].birth, sizeof(emp[i].birth), file); emp[i].birth[strcspn(emp[i].birth, "\n")] = 0;
        fgets(emp[i].gender, sizeof(emp[i].gender), file); emp[i].gender[strcspn(emp[i].gender, "\n")] = 0;
    }

    // Load tasks
    fscanf(file, "%d\n", taskCount);
    for (int i = 0; i < *taskCount; i++){
        fscanf(file, "%d\n", &tasks[i].task_id);
        fscanf(file, "%d\n", &tasks[i].employee_id);
        fgets(tasks[i].description, sizeof(tasks[i].description), file); tasks[i].description[strcspn(tasks[i].description, "\n")] = 0;
        fgets(tasks[i].date, sizeof(tasks[i].date), file); tasks[i].date[strcspn(tasks[i].date, "\n")] = 0;
        fgets(tasks[i].time, sizeof(tasks[i].time), file); tasks[i].time[strcspn(tasks[i].time, "\n")] = 0;
        fgets(tasks[i].deadline, sizeof(tasks[i].deadline), file); tasks[i].deadline[strcspn(tasks[i].deadline, "\n")] = 0;
        fscanf(file, "%d\n", &tasks[i].time_spent_day);
        fscanf(file, "%d\n", &tasks[i].time_spent_hour);
        fscanf(file, "%d\n", &tasks[i].time_spent_minute);
        fscanf(file, "%d\n", &tasks[i].complete);
        fgets(tasks[i].complete_at, sizeof(tasks[i].complete_at), file); tasks[i].complete_at[strcspn(tasks[i].complete_at, "\n")] = 0;
    }

    fclose(file);
    printf("Data loaded successfully.\n");
}


int main(){
    //call login function
    if(!login()){
        return 0; // Exit if login fails
    }
    char ownername[100];
    printf("\033[1;36m###===[  Welcome to \033[1;33mO.S Group\033[1;36m Employee Task Management  ]===###\033[0m\n");
    printf("\033[1;34mEnter system owner's name: \033[0m");
    fgets(ownername, sizeof(ownername), stdin);
    ownername[strcspn(ownername, "\n")] = 0; // Remove newline character
    
    Employee emp[MAX_EMPLOYEE];
    Task tasks[MAX_TASK];
    int empCount = 0, taskCount = 0;
    loadData(emp, &empCount, tasks, &taskCount);
    int choice;
    do{
        printf("\n\033[1;32m#==== \033[1;36m%s\033[1;32m's Employee Task Management System ====#\033[0m\n", ownername);
        printf("\033[1;34m 1.\033[0m Add Employee\n");
        printf("\033[1;34m 2.\033[0m Assign Task\n");
        printf("\033[1;34m 3.\033[0m Mark Task Completed\n");
        printf("\033[1;34m 4.\033[0m Log Time Spent\n");
        printf("\033[1;34m 5.\033[0m View Employee Task Summary\n");
        printf("\033[1;34m 6.\033[0m List Employees\n");
        printf("\033[1;34m 7.\033[0m View Dashboard\n");
        printf("\033[1;34m 8.\033[0m Save Data\n");
        printf("\033[1;34m 9.\033[0m Delete Employee\n");
        printf("\033[1;34m10.\033[0m Save Data to CSV\n");
        printf("\033[1;31m 0.\033[0m Exit\n");
        printf("\033[1;33mEnter your choice (0-10): \033[0m");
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
            case 9: deleteEmployee(emp, &empCount); break;
            case 10: saveDataCSV(emp, empCount, tasks, taskCount); break;
            case 0: 
                printf("\033[1;31mExiting the system...\n Goodbye!\033[0m\n"); 
                break;
            default: 
                printf("\033[1;31mInvalid choice. Please choose again [0-10].\033[0m\n"); 
                break;
  
        }
    }while(choice != 0);
    return 0;
}

