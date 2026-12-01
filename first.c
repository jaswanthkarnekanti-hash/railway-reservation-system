#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define DATA_FILE "railway_bookings.dat"
#define MAX_BOOKINGS 500
#define MAX_SEATS 40
#define NAME_LEN 50
#define DATE_LEN 12
 
typedef struct {
    int pnr;
    char name[NAME_LEN];
    int age;
    int trainNo;
    char trainName[40];
    char source[30];
    char destination[30];
    char journeyDate[DATE_LEN];
    int seatNo;
    float fare;
    int active;
} Booking;
 
Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;
 
const int trainNumbers[] = {12727, 12728, 17015};
const char *trainNames[] = {
    "Godavari Express", "Hussain Sagar Express", "Visakha Express"
};
const char *sources[] = {"Hyderabad", "Hyderabad", "Hyderabad"};
const char *destinations[] = {"Visakhapatnam", "Mumbai", "Chennai"};
const float fares[] = {650.0f, 720.0f, 580.0f};
 
void loadBookings(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        bookingCount = 0;
        return;
    }
    fread(&bookingCount, sizeof(int), 1, fp);
    if (bookingCount < 0 || bookingCount > MAX_BOOKINGS) {
        bookingCount = 0;
        fclose(fp);
        return;
    }
    fread(bookings, sizeof(Booking), bookingCount, fp);
    fclose(fp);
}
 
int saveBookings(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("Unable to save booking records.\n");
        return 0;
    }
    fwrite(&bookingCount, sizeof(int), 1, fp);
    fwrite(bookings, sizeof(Booking), bookingCount, fp);
    fclose(fp);
    return 1;
}
 
int readNumber(const char *message, int min, int max) {
    int value;
    printf("%s", message);
    while (scanf("%d", &value) != 1 || value < min || value > max) {
        printf("Invalid input. Enter a value from %d to %d: ", min, max);
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return value;
}
 
void showTrains(void) {
    int i;
    printf("\nAVAILABLE TRAINS\n");
    printf("----------------------------------------------------------------\n");
    printf("No.   Train Number   Train Name             From       To\n");
    for (i = 0; i < 3; i++)
        printf("%d     %d       %-22s %-10s %s\n", i + 1,
               trainNumbers[i], trainNames[i], sources[i], destinations[i]);
    printf("----------------------------------------------------------------\n");
}
 
int seatBooked(int trainNo, const char *date, int seat) {
    int i;
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].active && bookings[i].trainNo == trainNo &&
            strcmp(bookings[i].journeyDate, date) == 0 &&
            bookings[i].seatNo == seat)
            return 1;
    }
    return 0;
}
 
void showSeats(int trainNo, const char *date) {
    int seat;
    printf("\nSEAT STATUS for %s\n", date);
    printf("[XX] = Booked   [01-40] = Available\n\n");
    for (seat = 1; seat <= MAX_SEATS; seat++) {
        if (seatBooked(trainNo, date, seat))
            printf("[XX] ");
        else
            printf("[%02d] ", seat);
        if (seat % 8 == 0) printf("\n");
    }
}
 
void bookTicket(void) {
    int choice, seat, i, pnr;
    char date[DATE_LEN];
    Booking b;
 
    if (bookingCount >= MAX_BOOKINGS) {
        printf("Booking storage is full.\n");
        return;
    }
 
    showTrains();
    choice = readNumber("Select train (1-3): ", 1, 3) - 1;
    printf("Enter journey date (DD-MM-YYYY): ");
    scanf("%11s", date);
    showSeats(trainNumbers[choice], date);
 
    seat = readNumber("Choose seat number (1-40): ", 1, MAX_SEATS);
    if (seatBooked(trainNumbers[choice], date, seat)) {
        printf("Seat is already booked. Please try another seat.\n");
        return;
    }
 
    memset(&b, 0, sizeof(b));
    pnr = 100001;
    for (i = 0; i < bookingCount; i++)
        if (bookings[i].pnr >= pnr) pnr = bookings[i].pnr + 1;
 
    b.pnr = pnr;
    b.trainNo = trainNumbers[choice];
    strcpy(b.trainName, trainNames[choice]);
    strcpy(b.source, sources[choice]);
    strcpy(b.destination, destinations[choice]);
    strcpy(b.journeyDate, date);
    b.seatNo = seat;
    b.fare = fares[choice];
    b.active = 1;
 
    printf("Enter passenger name: ");
    scanf(" %49[^\n]", b.name);
    b.age = readNumber("Enter passenger age: ", 1, 100);
 
    bookings[bookingCount++] = b;
    if (saveBookings()) {
        printf("\nBOOKING CONFIRMED\n");
        printf("PNR Number : %d\n", b.pnr);
        printf("Passenger  : %s\n", b.name);
        printf("Train      : %s (%d)\n", b.trainName, b.trainNo);
        printf("Route      : %s to %s\n", b.source, b.destination);
        printf("Date       : %s\n", b.journeyDate);
        printf("Seat       : %d\n", b.seatNo);
        printf("Fare       : Rs. %.2f\n", b.fare);
    } else {
        bookingCount--;
    }
}
 
void searchTicket(void) {
    int pnr, i, found = 0;
    pnr = readNumber("Enter PNR number: ", 1, 999999999);
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].pnr == pnr) {
            found = 1;
            printf("\nPNR: %d\nPassenger: %s\nTrain: %s\n",
                   bookings[i].pnr, bookings[i].name, bookings[i].trainName);
            printf("Route: %s to %s\nDate: %s\nSeat: %d\n",
                   bookings[i].source, bookings[i].destination,
                   bookings[i].journeyDate, bookings[i].seatNo);
            printf("Status: %s\n", bookings[i].active ? "CONFIRMED" : "CANCELLED");
            printf("Fare: Rs. %.2f\n", bookings[i].fare);
            break;
        }
    }
    if (!found) printf("No booking found for this PNR.\n");
}
 
void cancelTicket(void) {
    int pnr, i;
    pnr = readNumber("Enter PNR number to cancel: ", 1, 999999999);
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].pnr == pnr && bookings[i].active) {
            bookings[i].active = 0;
            if (saveBookings())
                printf("Ticket with PNR %d cancelled successfully.\n", pnr);
            else {
                bookings[i].active = 1;
                printf("Cancellation could not be saved.\n");
            }
            return;
        }
    }
    printf("Active ticket not found.\n");
}
 
void viewBookings(void) {
    int i, found = 0;
    printf("\nALL BOOKING RECORDS\n");
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].active) {
            printf("\nPNR: %d | Name: %s | Train: %s | Date: %s | Seat: %d\n",
                   bookings[i].pnr, bookings[i].name, bookings[i].trainName,
                   bookings[i].journeyDate, bookings[i].seatNo);
            found = 1;
        }
    }
    if (!found) printf("No active bookings available.\n");
}
 
void checkAvailability(void) {
    int choice;
    char date[DATE_LEN];
    showTrains();
    choice = readNumber("Select train (1-3): ", 1, 3) - 1;
    printf("Enter journey date (DD-MM-YYYY): ");
    scanf("%11s", date);
    showSeats(trainNumbers[choice], date);
}
 
int main(void) {
    int choice;
    loadBookings();
    do {
        printf("\n========================================\n");
        printf("       RAILWAY RESERVATION SYSTEM\n");
        printf("========================================\n");
        printf("1. View Available Trains\n");
        printf("2. Book Ticket\n");
        printf("3. Search Ticket (PNR)\n");
        printf("4. Check Seat Availability\n");
        printf("5. Cancel Ticket\n");
        printf("6. View All Bookings\n");
        printf("7. Exit\n");
        choice = readNumber("Enter your choice: ", 1, 7);
 
        switch (choice) {
            case 1: showTrains(); break;
            case 2: bookTicket(); break;
            case 3: searchTicket(); break;
            case 4: checkAvailability(); break;
            case 5: cancelTicket(); break;
            case 6: viewBookings(); break;
            case 7: printf("Thank you for using Railway Reservation System.\n"); break;
        }
    } while (choice != 7);
    return 0;
}