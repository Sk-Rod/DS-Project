#include <stdio.h>
#include <string.h>

#define MAX_SEATS 10
#define MAX_WAIT 20

struct Passenger {
    int id;
    char name[50];
    int age;
    int seatNo;
};

// Confirmed passenger array
struct Passenger confirmed[MAX_SEATS];

// Circular Queue for waiting passengers
struct Passenger waiting[MAX_WAIT];

int confirmedCount = 0;

// Circular Queue variables
int front = -1;
int rear = -1;
int waitingCount = 0;

int nextID = 101;


// ENQUEUE: Insert passenger into Circular Queue
void enqueue(struct Passenger p) {

    if (waitingCount == MAX_WAIT) {
        printf("\nWaiting List is Full!\n");
        return;
    }

    // First passenger
    if (front == -1) {
        front = 0;
        rear = 0;
    }
    else {
        // Move rear circularly
        rear = (rear + 1) % MAX_WAIT;
    }

    waiting[rear] = p;
    waitingCount++;

    printf("\nPassenger added to waiting list.\n");
}


// DEQUEUE: Remove passenger from front
struct Passenger dequeue() {

    struct Passenger p;

    if (waitingCount == 0) {
        printf("\nQueue Underflow!\n");
        p.id = -1;
        return p;
    }

    // Get first passenger
    p = waiting[front];

    // Only one passenger present
    if (front == rear) {
        front = -1;
        rear = -1;
    }
    else {
        // Move front circularly
        front = (front + 1) % MAX_WAIT;
    }

    waitingCount--;

    return p;
}


// FIND AVAILABLE SEAT
int getAvailableSeat() {

    for (int seat = 1; seat <= MAX_SEATS; seat++) {

        int found = 0;

        for (int i = 0; i < confirmedCount; i++) {

            if (confirmed[i].seatNo == seat) {
                found = 1;
                break;
            }
        }

        if (found == 0)
            return seat;
    }

    return -1;
}


// BOOK TICKET
void bookTicket() {

    struct Passenger p;

    if (confirmedCount == MAX_SEATS &&
        waitingCount == MAX_WAIT) {

        printf("\nBooking Failed!\n");
        printf("All seats and waiting list are full.\n");
        return;
    }

    printf("\nEnter Passenger Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Passenger Age: ");
    scanf("%d", &p.age);

    if (p.age <= 5 || p.age > 99) {
        printf("\nInvalid Age!\n");
        return;
    }

    p.id = nextID++;

    // If confirmed seats are available
    if (confirmedCount < MAX_SEATS) {

        p.seatNo = getAvailableSeat();

        confirmed[confirmedCount] = p;
        confirmedCount++;

        printf("\nTicket Booked Successfully!\n");
        printf("Passenger ID: %d\n", p.id);
        printf("Passenger Name: %s\n", p.name);
        printf("Seat Number: %d\n", p.seatNo);
    }

    // Otherwise add to Circular Queue
    else {

        p.seatNo = 0;

        enqueue(p);

        printf("Passenger ID: %d\n", p.id);
        printf("Waiting Position: %d\n", waitingCount);
    }
}


// CANCEL WAITING PASSENGER
void cancelWaitingPassenger(int id) {

    struct Passenger temp[MAX_WAIT];
    struct Passenger p;

    int originalCount = waitingCount;
    int found = 0;
    int tempCount = 0;

    // Remove passengers one by one
    for (int i = 0; i < originalCount; i++) {

        p = dequeue();

        if (p.id == id) {
            found = 1;
        }
        else {
            temp[tempCount] = p;
            tempCount++;
        }
    }

    // Restore remaining passengers
    for (int i = 0; i < tempCount; i++) {
        enqueue(temp[i]);
    }

    if (found) {
        printf("\nWaiting List Booking Cancelled!\n");
    }
    else {
        printf("\nPassenger Not Found!\n");
    }
}


// CANCEL TICKET
void cancelTicket() {

    int id, found = 0;
    struct Passenger p;

    printf("\nEnter Passenger ID to cancel: ");
    scanf("%d", &id);

    // Search confirmed passengers
    for (int i = 0; i < confirmedCount; i++) {

        if (confirmed[i].id == id) {

            found = 1;

            int seat = confirmed[i].seatNo;

            // Shift confirmed passenger records
            for (int j = i; j < confirmedCount - 1; j++) {
                confirmed[j] = confirmed[j + 1];
            }

            confirmedCount--;

            printf("\nTicket Cancelled Successfully!\n");

            // Promote first waiting passenger
            if (waitingCount > 0) {

                p = dequeue();

                p.seatNo = seat;

                confirmed[confirmedCount] = p;
                confirmedCount++;

                printf("\nWaiting Passenger Promoted!\n");
                printf("Passenger ID: %d\n", p.id);
                printf("Passenger Name: %s\n", p.name);
                printf("Seat Number: %d\n", p.seatNo);
            }

            break;
        }
    }

    // If not found in confirmed list,
    // search and cancel from waiting queue
    if (found == 0) {
        cancelWaitingPassenger(id);
    }
}


// DISPLAY CONFIRMED PASSENGERS
void displayConfirmed() {

    if (confirmedCount == 0) {
        printf("\nNo Confirmed Passengers!\n");
        return;
    }

    printf("\n----- CONFIRMED PASSENGERS -----\n");
    printf("ID\tName\t\tAge\tSeat\n");

    for (int i = 0; i < confirmedCount; i++) {

        printf("%d\t%-15s\t%d\t%d\n",
               confirmed[i].id,
               confirmed[i].name,
               confirmed[i].age,
               confirmed[i].seatNo);
    }
}


// DISPLAY WAITING LIST
void displayWaiting() {

    if (waitingCount == 0) {
        printf("\nWaiting List is Empty!\n");
        return;
    }

    printf("\n----- WAITING LIST -----\n");
    printf("ID\tName\t\tAge\tPosition\n");

    for (int i = 0; i < waitingCount; i++) {

        // Calculate circular index
        int index = (front + i) % MAX_WAIT;

        printf("%d\t%-15s\t%d\t%d\n",
               waiting[index].id,
               waiting[index].name,
               waiting[index].age,
               i + 1);
    }
}


// SEARCH PASSENGER
void searchPassenger() {

    int id;

    printf("\nEnter Passenger ID: ");
    scanf("%d", &id);

    // Search confirmed passengers
    for (int i = 0; i < confirmedCount; i++) {

        if (confirmed[i].id == id) {

            printf("\nPassenger Found!\n");
            printf("Name: %s\n", confirmed[i].name);
            printf("Age: %d\n", confirmed[i].age);
            printf("Seat Number: %d\n", confirmed[i].seatNo);
            printf("Status: Confirmed\n");

            return;
        }
    }

    // Search Circular Queue
    for (int i = 0; i < waitingCount; i++) {

        int index = (front + i) % MAX_WAIT;

        if (waiting[index].id == id) {

            printf("\nPassenger Found!\n");
            printf("Name: %s\n", waiting[index].name);
            printf("Age: %d\n", waiting[index].age);
            printf("Waiting Position: %d\n", i + 1);
            printf("Status: Waiting List\n");

            return;
        }
    }

    printf("\nPassenger Not Found!\n");
}


// MAIN FUNCTION
int main() {

    int choice;

    do {

        printf("\n====================================\n");
        printf("    RAILWAY RESERVATION SYSTEM\n");
        printf("====================================\n");

        printf("\n1. Book Ticket");
        printf("\n2. Cancel Ticket");
        printf("\n3. Display Confirmed Passengers");
        printf("\n4. Display Waiting List");
        printf("\n5. Search Passenger");
        printf("\n6. Check Available Seats");
        printf("\n0. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                bookTicket();
                break;

            case 2:
                cancelTicket();
                break;

            case 3:
                displayConfirmed();
                break;

            case 4:
                displayWaiting();
                break;

            case 5:
                searchPassenger();
                break;

            case 6:
                printf("\nAvailable Seats: %d\n",
                       MAX_SEATS - confirmedCount);

                printf("Waiting List Slots: %d\n",
                       MAX_WAIT - waitingCount);

              //  printf("Front: %d\n", front);
               // printf("Rear: %d\n", rear);
                break;

            case 0:
                printf("\nThank You for Using Railway Reservation System!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 0);

    return 0;
}