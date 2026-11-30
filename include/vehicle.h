#ifndef VEHICLE_H
#define VEHICLE_H

typedef struct Vehicle {
    int id;
    char plate_number[30];
    char vehicle_type[30];
    char entry_time[30];
    char exit_time[30];
    float parking_fee;
    int is_parked;
} Vehicle;

void register_vehicle(struct Vehicle *vehicles, int *count, int *capacity, int *vehicleId);
void display_vehicle(struct Vehicle *vehicles, int *count);
void search_vehicle(struct Vehicle *vehicles, int *count);
void delete_vehicle(struct Vehicle *vehicles, int *count);

#endif /* VEHICLE_H */