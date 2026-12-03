#ifndef PARKING_H
#define PARKING_H

#include "vehicle.h"

typedef struct Parking {
    int id;
    int vehicle_id;
    char entry_time[30];
    char exit_time[30];
    float parking_fee;
} Parking;

int create_parking(Parking *parkings, int *count, int capacity, int *parkingId,
                   const Vehicle *vehicle);

void display_parking(const Parking *parkings, const int *count);
void search_parking(const Parking *parkings, const int *count);
void delete_parking(Parking *parkings, int *count);

#endif /* PARKING_H */