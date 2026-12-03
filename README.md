# Parking Management

A C parking management project with an in-memory vehicle menu, data structures
for vehicles and parking visits, and CSV file read/write functions.

## Current status

- Vehicle records store an ID, plate number, and vehicle type.
- Parking records store an ID, a vehicle ID, entry and exit times, and a fee.
- The interactive vehicle menu supports registering, displaying, searching, and
  deleting vehicles in memory.
- Registering a vehicle automatically creates a parking record for it and asks
  for its entry time.
- Parking exit/fee workflows are not implemented yet.
- File functions are implemented, but the menu does not load or save data yet.
- `tests/test_vehicle.c` is empty, and there is no configured Makefile.

## Requirements

- A C compiler, such as GCC or Clang, available as `cc`.
- A shell for the commands below (for example, Bash on Linux).

No external libraries are currently required.

## Build and run

From the repository root:

```sh
mkdir -p build
cc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/vehicle.c src/parking.c src/file.c -o build/parking_management
./build/parking_management
```

The menu currently stores data only for the lifetime of the program. The
functions in `file.h` can read and write the records, but the menu does not call
them yet. Build automation is not configured, so use the compiler command above.

## Project layout

```text
parking_management/
├── build/                 # Local build output directory
├── data/
│   └── parking.csv        # Empty data file placeholder
├── include/
│   ├── file.h             # File storage declarations
│   ├── parking.h          # Parking record data type
│   └── vehicle.h          # Vehicle data type and vehicle operations
├── src/
│   ├── file.c             # CSV file storage implementation
│   ├── main.c             # Application entry point
│   ├── parking.c          # Creates parking records for vehicles
│   └── vehicle.c          # In-memory vehicle operations
├── tests/
│   └── test_vehicle.c     # Vehicle test placeholder
├── LICENSE                # MIT license
├── Makefile               # Empty build automation placeholder
└── README.md
```

## Data model

`Vehicle` contains vehicle identity and description only. Each `Parking` record
refers to its vehicle through the integer `vehicle_id`, allowing one vehicle to
have multiple parking visits. A visit with an empty `exit_time` can represent
an active parking session once parking workflows are implemented.

## File storage functions

Include `file.h` and pass a filename to the functions. `create_file` creates an
empty file if it does not exist and preserves existing contents. The write
functions replace the file with the supplied records; the read functions load
records into a dynamic array, increasing its capacity when needed. Every
function returns `1` on success and `0` on failure.

The files use comma-separated rows without a header:

```text
vehicle: 1,ABC123,Car
parking: 1,1,2026-12-03T19:00,,0
```

Vehicle plate/type and parking times must not contain commas or newlines. The
caller owns and must free any arrays allocated or expanded by a read function.

## Development

Next steps include connecting file loading/saving to the menu, implementing
parking exit/fee workflows, and adding tests and build targets.

The empty `.gitignore` does not exclude generated binaries. Keep local build
artifacts out of commits.

## License

This project is licensed under the [MIT License](LICENSE).
