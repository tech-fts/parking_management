#ifndef VEHICLE_H
#define VEHICLE_H

struct Vehicle {
    int id;
    char plate_number[30];
    char vehicle_type[30];
    char entry_time[30];
    char exit_time[30];
    float parking_fee;
    int is_parked;
};

void register_vehicle(struct Vehicle *vehicles, int *count, int *capacity, int *vehicleId);

#endif VEHICLE_H