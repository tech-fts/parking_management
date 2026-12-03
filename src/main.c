#include <stdio.h>
#include <stdlib.h>
#include "parking.h"
#include "vehicle.h"

void vehicle_service(void){
    int init_capacity = 5, count = 0;
    Vehicle *vehicles = malloc(init_capacity * sizeof(*vehicles));
    Parking *parkings = malloc(init_capacity * sizeof(*parkings));
    int vehicleId = 1;
    int parkingCount = 0;
    int parkingId = 1;

    if (vehicles == NULL || parkings == NULL) {
        printf("Memory allocation failed.\n");
        free(vehicles);
        free(parkings);
        return;
    }

    int vehicle_option;

    printf("Enter option for vehicle\n");
    printf("1. Add vehicle:\n");
    printf("2. Display vehicle:\n");
    printf("3. Search vehicle:\n");
    printf("4. Delete vehicle: ");
    if (scanf("%d", &vehicle_option) != 1) {
        printf("Invalid vehicle option.\n");
        free(vehicles);
        free(parkings);
        return;
    }

    switch(vehicle_option){
        case 1: {
            char choice = 'y';
            while (choice == 'y' || choice == 'Y') {
                int previousCount = count;
                register_vehicle(vehicles, &count, &init_capacity, &vehicleId);
                if (count == previousCount) {
                    break;
                }

                if (!create_parking(parkings, &parkingCount, init_capacity,
                                    &parkingId, &vehicles[previousCount])) {
                    break;
                }

                if (count == init_capacity) {
                    printf("Vehicle storage is full.\n");
                    break;
                }

                printf("Register another vehicle and create its parking record? (y/n): ");
                if (scanf(" %c", &choice) != 1) {
                    printf("Unable to read choice.\n");
                    break;
                }
            }
            break;
        }
        case 2:
            display_vehicle(vehicles, &count);
            break;

        case 3:
            search_vehicle(vehicles, &count);
            break;

        case 4:
            delete_vehicle(vehicles, &count);
            break;

        default:
            printf("Invalid option");
            break;
    }

    free(vehicles);
    free(parkings);
}

void parking_service(void){
    int init_capacity = 5, count = 0;
    Parking *parkings = malloc(init_capacity * sizeof(*parkings));
    Vehicle *vehicles = malloc(init_capacity * sizeof(*vehicles));
    int parkingCount = 0;
    int parkingId = 1;

    if (parkings == NULL || vehicles == NULL) {
        printf("Memory allocation failed.\n");
        free(parkings);
        free(vehicles);
        return;
    }

    int parking_option;

    printf("Enter option for parking\n");
    printf("1. Create parking:\n");
    printf("2. Display parking:\n");
    printf("3. Search parking:\n");
    printf("4. Delete parking: ");
    if (scanf("%d", &parking_option) != 1) {
        printf("Invalid parking option.\n");
        free(parkings);
        free(vehicles);
        return;
    }

    switch(parking_option){
        case 1: {
            char choice = 'y';
            while (choice == 'y' || choice == 'Y') {
                if (count >= init_capacity) {
                    printf("Parking storage is full.\n");
                    break;
                }

                if (!create_parking(parkings, &parkingCount, init_capacity,
                                    &parkingId, &vehicles[count])) {
                    break;
                }

                count++;

                printf("Create another parking record? (y/n): ");
                if (scanf(" %c", &choice) != 1) {
                    printf("Unable to read choice.\n");
                    break;
                }
            }
            break;
        }
        case 2:
            display_parking(parkings, &count);
            break;

        case 3:
            search_parking(parkings, &count);
            break;

        case 4:
            delete_parking(parkings, &count);
            break;

        default:
            printf("Invalid option");
            break;
    }

    free(parkings);
    free(vehicles);
}

int main(){
    printf("Welcome to parking management");

    int mainOpt;

    printf("Enter option to continue...\n");
    printf("1. vehicle service:\n");
    printf("2. parking management:\n");
    if (scanf("%d", &mainOpt) != 1) {
        printf("Invalid option.\n");
        return 1;
    }

    switch(mainOpt){
        case 1:
            vehicle_service();
            break;
        
        case 2:
            parking_service();
            break;

        default:
            printf("Enter  correct option...");
            break;
    }
    return 0;
}