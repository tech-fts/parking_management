#include <stdio.h>
#include <string.h>
#include "vehicle.h"

void register_vehicle(Vehicle *vehicles, int *count, int *capacity, int *vehicleId){
    if (vehicles == NULL || count == NULL || capacity == NULL || vehicleId == NULL) {
        printf("Unable to register vehicle: invalid vehicle storage.\n");
        return;
    }

    if (*count >= *capacity) {
        printf("Vehicle storage is full.\n");
        return;
    }

    Vehicle *vehicle = &vehicles[*count];
    vehicle->id = *vehicleId;
    printf("Enter vehicle plate number: ");
    if (scanf("%29s", vehicle->plate_number) != 1) {
        printf("Unable to read plate number.\n");
        return;
    }

    printf("Enter vehicle type: ");
    if (scanf("%29s", vehicle->vehicle_type) != 1) {
        printf("Unable to read vehicle type.\n");
        return;
    }

    (*count)++;
    (*vehicleId)++;
    printf("\nVehicle registered successfully!\n");
}

void display_vehicle(const Vehicle *vehicles, const int *count){
    if (vehicles == NULL || count == NULL) {
        printf("Unable to display vehicles: invalid vehicle storage.\n");
        return;
    }

    if (*count == 0) {
        printf("There are no vehicles to view.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        printf("Vehicle ID: %d\n", vehicles[i].id);
        printf("Plate Number: %s\n", vehicles[i].plate_number);
        printf("Vehicle Type: %s\n", vehicles[i].vehicle_type);
        printf("-------------------------\n");
    }
}

void search_vehicle(const Vehicle *vehicles, const int *count){
    if (vehicles == NULL || count == NULL) {
        printf("Unable to search vehicles: invalid vehicle storage.\n");
        return;
    }

    if (*count == 0) {
        printf("There are no vehicles to search.\n");
        return;
    }

    char searchPlate[30];
    printf("Enter vehicle plate number to search: ");
    if (scanf("%29s", searchPlate) != 1) {
        printf("Unable to read plate number.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (strcmp(vehicles[i].plate_number, searchPlate) == 0) {
            printf("Vehicle ID: %d\n", vehicles[i].id);
            printf("Plate Number: %s\n", vehicles[i].plate_number);
            printf("Vehicle Type: %s\n", vehicles[i].vehicle_type);
            return;
        }
    }

    printf("Vehicle with plate number %s not found.\n", searchPlate);
}

void delete_vehicle(Vehicle *vehicles, int *count){
    if (vehicles == NULL || count == NULL) {
        printf("Unable to delete vehicle: invalid vehicle storage.\n");
        return;
    }

    if (*count == 0) {
        printf("There are no vehicles to delete.\n");
        return;
    }

    char deletePlate[30];
    printf("Enter vehicle plate number to delete: ");
    if (scanf("%29s", deletePlate) != 1) {
        printf("Unable to read plate number.\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (strcmp(vehicles[i].plate_number, deletePlate) == 0) {
            for (int j = i; j < *count - 1; j++) {
                vehicles[j] = vehicles[j + 1];
            }
            (*count)--;
            printf("Vehicle with plate number %s deleted successfully.\n", deletePlate);
            return;
        }
    }

    printf("Vehicle with plate number %s not found.\n", deletePlate);
}