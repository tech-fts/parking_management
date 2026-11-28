# Parking Management

A C project scaffold for a parking management application. The repository has
places for parking logic, vehicle handling, file storage, and tests, but those
modules are not implemented yet.

## Current status

- `src/main.c` contains an entry point that returns successfully without output.
- The remaining source files and headers are empty placeholders.
- `data/parking.csv` is empty; no data format or persistence behavior is defined.
- `tests/test_vehicle.c` is empty; there are no runnable tests yet.
- `Makefile` and `.gitignore` are empty.

There is currently no parking workflow, interactive menu, or vehicle management
functionality to use.

## Requirements

- A C compiler, such as GCC or Clang, available as `cc`.
- A shell for the commands below (for example, Bash on Linux).

No external libraries are currently required.

## Build and run

From the repository root:

```sh
mkdir -p build
cc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c -o build/parking_management
./build/parking_management
```

The program currently prints nothing and exits with status `0`. You can check
the exit status immediately after running it:

```sh
echo $?
```

Only `src/main.c` is needed for the current executable. Add the other source
files to the build command as their implementations are introduced. Build
automation is not configured, so use the compiler command above until the
Makefile is implemented.

## Project layout

```text
parking_management/
├── build/                 # Local build output directory
├── data/
│   └── parking.csv        # Empty data file placeholder
├── include/
│   ├── file.h             # File storage declarations placeholder
│   ├── parking.h          # Parking declarations placeholder
│   └── vehicle.h          # Vehicle declarations placeholder
├── src/
│   ├── file.c             # File storage implementation placeholder
│   ├── main.c             # Application entry point
│   ├── parking.c          # Parking implementation placeholder
│   └── vehicle.c          # Vehicle implementation placeholder
├── tests/
│   └── test_vehicle.c     # Vehicle test placeholder
├── LICENSE                # MIT license
├── Makefile               # Empty build automation placeholder
└── README.md
```

## Development

The next steps are to define the vehicle and parking data structures, implement
the corresponding modules, decide on a storage format, and add tests and build
targets. These are suggested development steps, not existing capabilities.

The empty `.gitignore` does not exclude generated binaries. Keep local build
artifacts out of commits.

## License

This project is licensed under the [MIT License](LICENSE).
