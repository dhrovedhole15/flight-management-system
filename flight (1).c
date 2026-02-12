#include <stdio.h>
#include <string.h>

#define MAX_FLIGHTS 5
#define MAX_PASSENGERS 50


struct Flight {
    int id;
    char destination[50];
    char time[10];
    int isDelayed; 
    int reservationCount; 
    int passengerIDs[MAX_PASSENGERS]; 
    char passengerNames[MAX_PASSENGERS][50]; 
};

void display(struct Flight flight) {
    printf("\nFlight ID: %d\n", flight.id);
    printf("Destination: %s\n", flight.destination);
    printf("Departure Time: %s\n", flight.time);
    if (flight.isDelayed) {
        printf("Status: Delayed\n");
    } else {
        printf("Status: On time\n");
    }
}


void displayflights(struct Flight flights[], int flightCount) {
    printf("\nUpcoming Flights:\n");
    for (int i = 0; i < flightCount; i++) {
        printf("\nFlight ID: %d\n", flights[i].id);
        printf("Destination: %s\n", flights[i].destination);
        printf("Departure Time: %s\n", flights[i].time);
        printf("Status: %s\n", flights[i].isDelayed ? "Delayed" : "On time");
    }
}

void reserve(struct Flight *flight, int passengerID, char passengerName[]) {
    if (flight->reservationCount >= MAX_PASSENGERS) {
        printf("Flight is fully booked.\n");
    } else {
        flight->passengerIDs[flight->reservationCount] = passengerID;
        strcpy(flight->passengerNames[flight->reservationCount], passengerName); 
        flight->reservationCount++;
        printf("Ticket for Flight %d has been successfully booked by %s.\n", flight->id, passengerName);
    }
}

void cancel(struct Flight *flight, int passengerID) {
    int found = 0;
    for (int i = 0; i < flight->reservationCount; i++) {
        if (flight->passengerIDs[i] == passengerID) {
            found = 1;
            printf("Reservation canceled for Passenger: %s (ID: %d)\n", flight->passengerNames[i], passengerID);
            for (int j = i; j < flight->reservationCount - 1; j++) {
                flight->passengerIDs[j] = flight->passengerIDs[j + 1];
                strcpy(flight->passengerNames[j], flight->passengerNames[j + 1]); 
            }
            flight->reservationCount--;
            break;
        }
    }
    if (!found) {
        printf("Reservation not found for Passenger ID: %d\n", passengerID);
    }
}

int main() {
  
    struct Flight flights[MAX_FLIGHTS] = {
        {101, "Nagpur", "10:00 AM", 0, 0, {0}, {0}},
        {102, "Delhi", "12:00 PM", 1, 0, {0}, {0}},
        {103, "Bhopal", "2:00 PM", 0, 0, {0}, {0}},
        {104, "Mumbai", "4:00 PM", 1, 0, {0}, {0}},
        {105, "Pune", "6:00 PM", 0, 0, {0}, {0}}
    };

    int choice, flightID, passengerID;
    char passengerName[50];

    while (1) {
        printf("\nFlight Reservation System\n");
        printf("1. View Flight Status\n");
        printf("2. Reserve a Flight\n");
        printf("3. Cancel Reservation\n");
        printf("4. Display All Upcoming Flights\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Flight ID to view status: ");
                scanf("%d", &flightID);
                for (int i = 0; i < MAX_FLIGHTS; i++) {
                    if (flights[i].id == flightID) {
                        display(flights[i]);
                        break;
                    }
                }
                break;

            case 2:
                printf("Enter Flight ID to reserve: ");
                scanf("%d", &flightID);
                printf("Enter Passenger ID: ");
                scanf("%d", &passengerID);
                printf("Enter Passenger Name: ");
                scanf(" %[^\n]%*c", passengerName); 
                for (int i = 0; i < MAX_FLIGHTS; i++) {
                    if (flights[i].id == flightID) {
                        reserve(&flights[i], passengerID, passengerName);
                        break;
                    }
                }
                break;

            case 3:
                printf("Enter Flight ID to cancel reservation: ");
                scanf("%d", &flightID);
                printf("Enter Passenger ID: ");
                scanf("%d", &passengerID);
                for (int i = 0; i < MAX_FLIGHTS; i++) {
                    if (flights[i].id == flightID) {
                        cancel(&flights[i], passengerID);
                        break;
                    }
                }
                break;

            case 4:
                displayflights(flights, MAX_FLIGHTS);
                break;

            case 5:
                printf("Exiting system.\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
