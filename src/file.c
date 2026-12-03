#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"

#define INITIAL_CAPACITY 8
#define RECORD_LINE_SIZE 256

static int valid_text_field(const char *value) {
    return value != NULL && strchr(value, ',') == NULL &&
           strchr(value, '\n') == NULL && strchr(value, '\r') == NULL;
}

static int grow_array(void **items, int *capacity, size_t item_size) {
    if (*capacity > INT_MAX / 2 || (size_t)(*capacity == 0 ? INITIAL_CAPACITY : *capacity * 2) >
                                      (size_t)-1 / item_size) {
        fprintf(stderr, "Cannot grow data array any further.\n");
        return 0;
    }

    int new_capacity = *capacity == 0 ? INITIAL_CAPACITY : *capacity * 2;
    void *new_items = realloc(*items, (size_t)new_capacity * item_size);
    if (new_items == NULL) {
        fprintf(stderr, "Memory allocation failed while reading data.\n");
        return 0;
    }

    *items = new_items;
    *capacity = new_capacity;
    return 1;
}

static int prepare_read(void *items, int *count, int *capacity,
                       const char *filename) {
    if (filename == NULL || count == NULL || capacity == NULL ||
        *capacity < 0 || (items == NULL && *capacity > 0)) {
        fprintf(stderr, "Invalid arguments when reading data.\n");
        return 0;
    }

    *count = 0;
    return 1;
}

static int split_fields(char *line, char **fields, size_t field_count) {
    size_t length = strlen(line);
    while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
        line[--length] = '\0';
    }

    char *field = line;
    for (size_t i = 0; i < field_count; i++) {
        fields[i] = field;
        char *comma = strchr(field, ',');
        if (i + 1 < field_count) {
            if (comma == NULL) {
                return 0;
            }
            *comma = '\0';
            field = comma + 1;
        } else if (comma != NULL) {
            return 0;
        }
    }
    return 1;
}

static int parse_int_field(const char *field, int *value) {
    char *end = NULL;
    errno = 0;
    long parsed = strtol(field, &end, 10);
    if (errno != 0 || end == field || *end != '\0' ||
        parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

static int parse_float_field(const char *field, float *value) {
    char *end = NULL;
    errno = 0;
    float parsed = strtof(field, &end);
    if (errno != 0 || end == field || *end != '\0' || !isfinite(parsed)) {
        return 0;
    }
    *value = parsed;
    return 1;
}

static int finish_read(FILE *file, int successful, const char *filename) {
    if (ferror(file)) {
        fprintf(stderr, "Error reading '%s'.\n", filename);
        successful = 0;
    }
    if (fclose(file) != 0) {
        fprintf(stderr, "Error closing '%s' after reading.\n", filename);
        successful = 0;
    }
    return successful;
}

int create_file(const char *filename) {
    if (filename == NULL) {
        fprintf(stderr, "Cannot create a file with a null filename.\n");
        return 0;
    }

    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror(filename);
        return 0;
    }
    if (fclose(file) != 0) {
        perror(filename);
        return 0;
    }
    return 1;
}

int write_vehicles_to_file(const char *filename, const Vehicle *vehicles, int count) {
    if (filename == NULL || count < 0 || (count > 0 && vehicles == NULL)) {
        fprintf(stderr, "Invalid arguments when writing vehicle data.\n");
        return 0;
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror(filename);
        return 0;
    }

    int successful = 1;
    for (int i = 0; i < count; i++) {
        if (!valid_text_field(vehicles[i].plate_number) ||
            !valid_text_field(vehicles[i].vehicle_type)) {
            fprintf(stderr, "Vehicle %d contains a comma or newline, which CSV cannot store.\n",
                    vehicles[i].id);
            successful = 0;
            break;
        }
        if (fprintf(file, "%d,%s,%s\n", vehicles[i].id,
                    vehicles[i].plate_number, vehicles[i].vehicle_type) < 0) {
            perror(filename);
            successful = 0;
            break;
        }
    }

    if (fclose(file) != 0) {
        perror(filename);
        successful = 0;
    }
    return successful;
}

int write_parkings_to_file(const char *filename, const Parking *parkings, int count) {
    if (filename == NULL || count < 0 || (count > 0 && parkings == NULL)) {
        fprintf(stderr, "Invalid arguments when writing parking data.\n");
        return 0;
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror(filename);
        return 0;
    }

    int successful = 1;
    for (int i = 0; i < count; i++) {
        if (!valid_text_field(parkings[i].entry_time) ||
            !valid_text_field(parkings[i].exit_time) ||
            !isfinite(parkings[i].parking_fee)) {
            fprintf(stderr, "Parking record %d contains invalid data.\n", parkings[i].id);
            successful = 0;
            break;
        }
        if (fprintf(file, "%d,%d,%s,%s,%.9g\n", parkings[i].id,
                    parkings[i].vehicle_id, parkings[i].entry_time,
                    parkings[i].exit_time, (double)parkings[i].parking_fee) < 0) {
            perror(filename);
            successful = 0;
            break;
        }
    }

    if (fclose(file) != 0) {
        perror(filename);
        successful = 0;
    }
    return successful;
}

int read_vehicles_from_file(const char *filename, Vehicle **vehicles, int *count,
                            int *capacity) {
    if (vehicles == NULL) {
        fprintf(stderr, "Invalid vehicle array when reading data.\n");
        return 0;
    }
    if (!prepare_read(*vehicles, count, capacity, filename)) {
        return 0;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror(filename);
        return 0;
    }

    char line[RECORD_LINE_SIZE];
    int successful = 1;
    int line_number = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        if (strchr(line, '\n') == NULL && !feof(file)) {
            fprintf(stderr, "%s:%d: record line is too long.\n", filename, line_number);
            successful = 0;
            break;
        }

        char *fields[3];
        Vehicle vehicle;
        if (!split_fields(line, fields, 3) ||
            !parse_int_field(fields[0], &vehicle.id) ||
            strlen(fields[1]) >= sizeof(vehicle.plate_number) ||
            strlen(fields[2]) >= sizeof(vehicle.vehicle_type)) {
            fprintf(stderr, "%s:%d: invalid vehicle record.\n", filename, line_number);
            successful = 0;
            break;
        }

        strcpy(vehicle.plate_number, fields[1]);
        strcpy(vehicle.vehicle_type, fields[2]);
        if (*count == *capacity &&
            !grow_array((void **)vehicles, capacity, sizeof(**vehicles))) {
            successful = 0;
            break;
        }
        (*vehicles)[(*count)++] = vehicle;
    }

    successful = finish_read(file, successful, filename);
    if (!successful) {
        *count = 0;
    }
    return successful;
}

int read_parkings_from_file(const char *filename, Parking **parkings, int *count,
                            int *capacity) {
    if (parkings == NULL) {
        fprintf(stderr, "Invalid parking array when reading data.\n");
        return 0;
    }
    if (!prepare_read(*parkings, count, capacity, filename)) {
        return 0;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror(filename);
        return 0;
    }

    char line[RECORD_LINE_SIZE];
    int successful = 1;
    int line_number = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        if (strchr(line, '\n') == NULL && !feof(file)) {
            fprintf(stderr, "%s:%d: record line is too long.\n", filename, line_number);
            successful = 0;
            break;
        }

        char *fields[5];
        Parking parking;
        if (!split_fields(line, fields, 5) ||
            !parse_int_field(fields[0], &parking.id) ||
            !parse_int_field(fields[1], &parking.vehicle_id) ||
            strlen(fields[2]) >= sizeof(parking.entry_time) ||
            strlen(fields[3]) >= sizeof(parking.exit_time) ||
            !parse_float_field(fields[4], &parking.parking_fee)) {
            fprintf(stderr, "%s:%d: invalid parking record.\n", filename, line_number);
            successful = 0;
            break;
        }

        strcpy(parking.entry_time, fields[2]);
        strcpy(parking.exit_time, fields[3]);
        if (*count == *capacity &&
            !grow_array((void **)parkings, capacity, sizeof(**parkings))) {
            successful = 0;
            break;
        }
        (*parkings)[(*count)++] = parking;
    }

    successful = finish_read(file, successful, filename);
    if (!successful) {
        *count = 0;
    }
    return successful;
}