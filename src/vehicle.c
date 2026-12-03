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

void display_vehicle(struct Vehicle *vehicles, int *count){
    if(count == 0){
        printf("There is no more vehicle to view");
        return;
    }

    for(int i=0; i < count; i++){
        printf("Vehicle ID: %d\n", vehicles[i].id);
        printf("Plate Number: %s\n", vehicles[i].plate_number);
        printf("Vehicle Type: %s\n", vehicles[i].vehicle_type);
        printf("Entry Time: %s\n", vehicles[i].entry_time);
        printf("Exit Time: %s\n", vehicles[i].exit_time);
        printf("Parking Fee: %.2f\n", vehicles[i].parking_fee);
        printf("Is Parked: %d\n", vehicles[i].is_parked);
        printf("-------------------------\n");
    }
}

void search_vehicle(struct Vehicle *vehicles, int *count){
    if(count == 0){
        printf("There is no more vehicle to search");
        return;
    }

    char searchPlate[30];
    printf("Enter vehicle plate number to search: ");
    scanf("%29s", searchPlate);

    for(int i=0; i < count; i++){
        if(strcmp(vehicles[i].plate_number, searchPlate) == 0){
            printf("Vehicle ID: %d\n", vehicles[i].id);
            printf("Plate Number: %s\n", vehicles[i].plate_number);
            printf("Vehicle Type: %s\n", vehicles[i].vehicle_type);
            printf("Entry Time: %s\n", vehicles[i].entry_time);
            printf("Exit Time: %s\n", vehicles[i].exit_time);
            printf("Parking Fee: %.2f\n", vehicles[i].parking_fee);
            printf("Is Parked: %d\n", vehicles[i].is_parked);
            return;
        }
    }

    printf("Vehicle with plate number %s not found.\n", searchPlate);
}

void delete_vehicle(struct Vehicle *vehicles, int *count){
    if(count == 0){
        printf("There is no more vehicle to delete");
        return;
    }

    char deletePlate[30];
    printf("Enter vehicle plate number to delete: ");
    scanf("%29s", deletePlate);

    for(int i=0; i < count; i++){
        if(strcmp(vehicles[i].plate_number, deletePlate) == 0){
            // Shift all vehicles after the deleted one
            for(int j = i; j < count - 1; j++){
                vehicles[j] = vehicles[j + 1];
            }
            (*count)--;
            printf("Vehicle with plate number %s deleted successfully.\n", deletePlate);
            return;
        }
    }

    printf("Vehicle with plate number %s not found.\n", deletePlate);
}