#ifndef FILE_H
#define FILE_H

#include "vehicle.h"
#include "parking.h"

int create_file(const char *filename);
int write_vehicles_to_file(const char *filename, const Vehicle *vehicles, int count);
int write_parkings_to_file(const char *filename, const Parking *parkings, int count);
int read_vehicles_from_file(const char *filename, Vehicle **vehicles, int *count, int *capacity);
int read_parkings_from_file(const char *filename, Parking **parkings, int *count, int *capacity);

#endif /* FILE_H */