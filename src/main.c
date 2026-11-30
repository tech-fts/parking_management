#include <stdio.h>
#include <stdlib.h>
#include "vehicle.h"

void vehicle_service(){
    int init_capacity = 5, count = 0;
    struct Vehicle *vehicles = malloc(init_capacity * sizeof(*vehicles));
    int vehicleId = 000001;

    if (vehicles == NULL){
        printf("Memory allocation failed");
        return;
    }

    int vehicle_option;

    printf("Enter option for vehicle\n");
    printf("1. Add vehicle:\n");
    printf("2. Display vehicle:\n");
    printf("3. Search vehicle:\n");
    printf("4. Delete vehicle: ");
    scanf("%d", &vehicle_option);

    switch(vehicle_option){
        case 1:
            register_vehicle(vehicles,&count, &init_capacity, &vehicleId);
            break;
        
        case 2:
            display_vehicle(vehicles,&count);
            break;

        case 3:
            search_vehicle(vehicles,&count);
            break;

        case 4:
            delete_vehicle(vehicles,&count);
            break;

        default:
            printf("Invalid option");
            break;
    }
}

int main(){
    printf("Welcome to parking management");

    int mainOpt;

    printf("Enter option to continue...\n");
    printf("1. vehicle service:\n");
    printf("2. parking management:\n");
    scanf("%d", &mainOpt);

    switch(mainOpt){
        case 1:
            vehicle_service();
            break;
        
        case 2:
            printf("parking management on the way");
            break;

        default:
            printf("Enter  correct option...");
            break;
    }
    return 0;
}