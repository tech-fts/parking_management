#include <stdio.h>
#include "vehicle.h"

void register_vehicle(struct Vehicle *vehicles, int *count, int *capacity, int *vehicleId){
    if(vehicles == NULL && count == NULL){
        printf("memory are failed");
        return;
    }

    char choice;

    while(1){

        vehicles[*count].id = (*vehicleId);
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
        (*vehicleId)++;

        printf("\nVehicle registered successfully!\n");

        // 6. Ask whether to continue
        printf("Register another vehicle? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'n' || choice == 'N') {
            break;
        }
    }
}

void display_vehicle(Vehicle *vehicles, int count) {

    if (count == 0) {
        printf("There are no vehicles to display.\n");
        return;
    }

    printf("\n");
    printf("ID\tPlate Number\tVehicle Type\tEntry Time\tExit Time\tParking Fee\tStatus\n");

    for (int i = 0; i < count; i++) {

        printf("%d\t", vehicles[i].id);
        printf("%s\t", vehicles[i].plate_number);
        printf("%s\t", vehicles[i].vehicle_type);
        printf("%s\t", vehicles[i].entry_time);
        printf("%s\t", vehicles[i].exit_time);
        printf("%.2f\t", vehicles[i].parking_fee);

        if (vehicles[i].is_parked == 1) {
            printf("Parked\n");
        } else {
            printf("Exited\n");
        }
    }
}