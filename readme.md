# LeFasto

**LeFasto** is a lightweight command-line utility for quickly building and running C++ programs.

The project aims to simplify the development workflow by replacing several repetitive build and execution commands with
a single executable.

LeFasto supports both **CMake** and **Make**, automatically discovers executable files in the build directory and allows
you to launch them without manually specifying their names.

## Features

- **CMake support** — configure and build projects using CMake.
- **Make support** — build projects using Make, including basic MinGW compatibility on Windows.
- **Automatic executable discovery** — finds `.exe` files in the appropriate directory.
- **Automatic execution** — launches a single executable immediately.
- **Multiple executables** — choose whether to run all discovered programs sequentially or only the first one.
- **Cross-platform intent** — includes separate command handling for Windows and Unix-like systems.

## Usage

```bash
LeFasto [option]
```

### Available options

| Option   | Description                                                       |
|:---------|:------------------------------------------------------------------|
| `bc`     | Build the project using CMake, then run discovered executables.   |
| `bm`     | Build the project using Make, then run discovered executables.    |
| *(none)* | Search for executables in the application directory and run them. |

### Examples

Build using CMake:

```bash
LeFasto bc
```

Build using Make:

```bash
LeFasto bm
```

Run existing executables without building:

```bash
LeFasto
```

## Build process

### CMake

When using `bc`, LeFasto:

1. Configures the project using `cmake -S`.
2. Creates or updates the `build` directory.
3. Builds the project using the Release configuration.
4. Searches the build directory for `.exe` files.
5. Runs the discovered executable or asks for confirmation if multiple executables are found.

### Make

When using `bm`, LeFasto:

1. Checks whether a `build` directory contains a `Makefile` or `makefile`.
2. Uses that directory if a Makefile is found; otherwise, uses the application directory.
3. Executes `make all`.
4. Searches the selected directory for `.exe` files.
5. Runs the discovered executable or asks for confirmation if multiple executables are found.

## Execution behavior

LeFasto handles executable discovery and execution automatically.

- **No executables found:** displays a notification and exits.
- **One executable found:** launches it immediately.
- **Multiple executables found:** asks whether to launch all of them sequentially (`y`) or only the first one (`n`).
- **Build failure:** stops execution and returns a non-zero exit code.

Executables are sorted alphabetically before execution.

## Requirements

- C++17 or newer.
- A C++ compiler with `std::filesystem` support.
- CMake (for `bc`).
- Make (for `bm`).
- A configured environment where the required build tools are available through `PATH`.

## Platform support

The code includes platform-specific command handling for:

- Windows
- Linux and other Unix-like systems

Windows support includes detection of alternative MinGW Make executable names.

## Project status

LeFasto is a small personal utility project focused on reducing repetitive development tasks.

The implementation is intentionally lightweight and relies primarily on the C++ standard library and existing build
tools.

## Disclaimer

LeFasto is currently under active development. Features, behavior, and overall stability are subject to change. Proper
functionality is not guaranteed.