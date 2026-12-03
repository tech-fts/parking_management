#include <stdio.h>
#include "parking.h"

int create_parking(Parking *parkings, int *count, int capacity, int *parkingId,
                   const Vehicle *vehicle) {
    if (parkings == NULL || count == NULL || parkingId == NULL || vehicle == NULL) {
        printf("Unable to create parking record: invalid data.\n");
        return 0;
    }

    if (*count >= capacity) {
        printf("Parking record storage is full.\n");
        return 0;
    }

    Parking *parking = &parkings[*count];
    parking->id = *parkingId;
    parking->vehicle_id = vehicle->id;

    printf("Enter parking entry time for vehicle %s: ", vehicle->plate_number);
    if (scanf("%29s", parking->entry_time) != 1) {
        printf("Unable to read parking entry time.\n");
        return 0;
    }

    parking->exit_time[0] = '\0';
    parking->parking_fee = 0.0f;
    (*count)++;
    (*parkingId)++;

    printf("Parking record created for vehicle ID %d.\n", vehicle->id);
    return 1;
}

void display_parking(const Parking *parkings, const int *count) {
    if (parkings == NULL || count == NULL) {
        printf("Unable to display parking records: invalid parking storage.\n");
        return;
    }

    if (*count == 0) {
        printf("There are no parking records to view.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        printf("Parking ID: %d\n", parkings[i].id);
        printf("Vehicle ID: %d\n", parkings[i].vehicle_id);
        printf("Entry Time: %s\n", parkings[i].entry_time);
        printf("Exit Time: %s\n", parkings[i].exit_time);
        printf("Parking Fee: %.2f\n", parkings[i].parking_fee);
        printf("-------------------------\n");
    }
}

void search_parking(const Parking *parkings, const int *count) {
    if (parkings == NULL || count == NULL) {
        printf("Unable to search parking records: invalid parking storage.\n");
        return;
    }

    if (*count == 0) {
        printf("There are no parking records to search.\n");
        return;
    }

    int searchId;
    printf("Enter parking ID to search: ");
    if (scanf("%d", &searchId) != 1) {
        printf("Invalid input for parking ID.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (parkings[i].id == searchId) {
            printf("Parking ID: %d\n", parkings[i].id);
            printf("Vehicle ID: %d\n", parkings[i].vehicle_id);
            printf("Entry Time: %s\n", parkings[i].entry_time);
            printf("Exit Time: %s\n", parkings[i].exit_time);
            printf("Parking Fee: %.2f\n", parkings[i].parking_fee);
            return;
        }
    }

    printf("Parking record with ID %d not found.\n", searchId);
}

void delete_parking(Parking *parkings, int *count) {
    if (parkings == NULL || count == NULL) {
        printf("Unable to delete parking record: invalid parking storage.\n");
        return;
    }

    if (*count == 0) {
        printf("There are no parking records to delete.\n");
        return;
    }

    int deleteId;
    printf("Enter parking ID to delete: ");
    if (scanf("%d", &deleteId) != 1) {
        printf("Invalid input for parking ID.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (parkings[i].id == deleteId) {
            for (int j = i; j < *count - 1; j++) {
                parkings[j] = parkings[j + 1];
            }
            (*count)--;
            printf("Parking record with ID %d deleted successfully.\n", deleteId);
            return;
        }
    }

    printf("Parking record with ID %d not found.\n", deleteId);
}