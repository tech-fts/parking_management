#ifndef VEHICLE_H
#define VEHICLE_H

typedef struct Vehicle {
    int id;
    char plate_number[30];
    char vehicle_type[30];
} Vehicle;

void register_vehicle(Vehicle *vehicles, int *count, int *capacity, int *vehicleId);
void display_vehicle(const Vehicle *vehicles, const int *count);
void search_vehicle(const Vehicle *vehicles, const int *count);
void delete_vehicle(Vehicle *vehicles, int *count);

#endif /* VEHICLE_H */