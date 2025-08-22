#include <stdio.h>
#include <string.h>

// GUEST INFORMATION STRUCTURE MANAGEMENT
typedef struct Room {
    char name[50];
    int phoneNumber;
    char checkInDate[11]; // Format: DD-MM-YYYY
    char checkInTime[9];  // Format: HH:MM:SS
    char checkOutDate[11]; // Format: DD-MM-YYYY
    char checkOutTime[9];  // Format: HH:MM:SS
    int numberOfGuests;
} Room;

// ROOM INFORMATION STRUCTURE
typedef struct RoomInfo {
    int roomNumber; // Room number
    Room rooms[50]; // Array for storing the number of rooms
    char status[50]; // Status of the room (e.g., available, booked)
} RoomInfo;

// Function to input room information
void inputRoomInfo(RoomInfo *roomInfo) {
    printf("Enter room number: ");
    scanf("%d", &roomInfo->roomNumber);
    printf("Enter room status (available/booked): ");
    scanf("%s", roomInfo->status);
}

// Function to input guest information
void inputGuestInfo(Room *room) {
    printf("Enter guest name: ");
    scanf("%s", room->name);
    printf("Enter phone number: ");
    scanf("%d", &room->phoneNumber);
    printf("Enter check-in date (DD-MM-YYYY): ");
    scanf("%s", room->checkInDate);
    printf("Enter check-in time (HH:MM:SS): ");
    scanf("%s", room->checkInTime);
    printf("Enter check-out date (DD-MM-YYYY): ");
    scanf("%s", room->checkOutDate);
    printf("Enter check-out time (HH:MM:SS): ");
    scanf("%s", room->checkOutTime);
    printf("Enter number of guests: ");
    scanf("%d", &room->numberOfGuests);
}
//Functtion to display room information
void displayRoomInfo(const RoomInfo *roomInfo) {    
    printf("Room Number: %d\n", roomInfo->roomNumber);
    printf("Room Status: %s\n", roomInfo->status);
}
// Function to display guest information
void displayGuestInfo(const Room *room) {
    printf("Guest Name: %s\n", room->name);
    printf("Phone Number: %d\n", room->phoneNumber);
    printf("Check-in Date: %s\n", room->checkInDate);
    printf("Check-in Time: %s\n", room->checkInTime);
    printf("Check-out Date: %s\n", room->checkOutDate);
    printf("Check-out Time: %s\n", room->checkOutTime);
    printf("Number of Guests: %d\n", room->numberOfGuests);
}
const char* findRoomByNumberStatus(RoomInfo *rooms, int roomCount, int roomNumber) {
    for(int i = 0; i < roomCount; i++){
        if (roomNumber == rooms[i].roomNumber){

        }return rooms[i].status;
    }
}
RoomInfo* findRoomByNumber(RoomInfo *rooms, int roomCount, int roomNumber) {
    for(int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber) {
            return &rooms[i];
        }
    }
    return NULL; 
}

int main(){
    int roomCount;
    printf("Enter the number of rooms:");
    scanf("%d", &roomCount);
    RoomInfo rooms[50]; //Array for storing room numbers and their statuses

     //Function for inputting the room & guest information
     for(int i = 0; i < roomCount; i++){
        printf("=========Room (%d) ==========\n", i + 1);
        inputRoomInfo(&rooms[i]);
        printf("Enter the number");
        int guestCount;
        scanf("%d", &guestCount);
        for(int j = 0; j <guestCount; j++){
            printf("=>Guest (%d): \n", j +1);
        inputGuestInfo(&rooms[i].rooms[j]);
    
        }
     }

    //Dashboard menu
    int choice;
    do{
        printf("=====Room Managemnet Menu====\n");
        printf("1. Display room by number\n");
        printf("2. View room status by number\n");
        printf("3. Display all rooms\n");
        printf("4. Exit\n");    
        printf("Verify your choice: ");
        scanf("%s", &choice);

        if(choice ==1){
            int searchRoomNum;
            printf("Please enter the roomnumber: ");
            scanf("%d", &searchRoomNum);
            RoomInfo *room = findRoomByNumber(rooms, roomCount, searchRoomNum);
            if(room != NULL){
                displayRoomInfo(room);
                for(int j = 0; j < 50; j++) {
                    if(strlen(room->rooms[j].name) > 0) { 
                        displayGuestInfo(&room->rooms[j]);
                    }
                }
            } else {
                printf("Room not found.\n");    
            }

        } else if(choice == 2){
            int searchRoomNum;
            printf("Please enter the room number: ");
            scanf("%d", &searchRoomNum);
            const char *status = findRoomByNumberStatus(rooms, roomCount, searchRoomNum);
            if(status != NULL) {
                printf("Room Status: %s\n", status);
            } else {
                printf("Room not found.\n");
            }
        } else if(choice == 3) {
            for(int i = 0; i < roomCount; i++) {
                displayRoomInfo(&rooms[i]);
                for(int j = 0; j < 50; j++) {
                    if(strlen(rooms[i].rooms[j].name) > 0) { // Check if guest information exists
                        displayGuestInfo(&rooms[i].rooms[j]);
                    }
                }
            }
        } else if(choice == 4) {
            printf("Exiting the program.\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
        
    } while(choice != 0);
    return 0;
}