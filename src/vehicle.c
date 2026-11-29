#include <stdio.h>
#include "./include/vehicle.h"

void register_vehicle(struct Vehicle *vehicles, int *count, int *capacity, int *vehicleId){
    if(vehicles == NULL && *count == NULL){
        printf("memory are failed");
        return;
    }

    char choice;

    while(1){

        (*vehicles)[*count].id = (*nextVehicleId);
        printf("Enter vehicle plate Number:");
        scanf("%29s", vehicles[*count].plate_number);

        printf("Enter vehicle vehicle type:");
        scanf("%29s", vehicles[*count].vehicle_type);

        printf("Enter vehicle entry time:");
        scanf("%29s", vehicles[*count].entry_time);

        printf("Enter vehicle exit time:");
        scanf("%29s", vehicles[*count].exit_time);

        printf("Enter parking fee for vehicle:");
        scanf("%.f", vehicles[*count].parking_fee);
        
        vehicles[*count].is_parked = 1;

        (*count)++;
        (*nextVehicleId)++;

        printf("\nVehicle registered successfully!\n");

        // 6. Ask whether to continue
        printf("Register another vehicle? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'n' || choice == 'N') {
            break;
        }
    }
}