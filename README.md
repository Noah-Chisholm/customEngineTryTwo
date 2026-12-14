
# customEngineTryTwo

A custom game engine developed from scratch as a personal learning project, focused on understanding rendering, engine architecture, and the underlying systems that power game engines through incremental, hands-on development.

## Current Status

The project is in early development. Development is currently focused on implementing the foundational systems of the engine before moving on to rendering and gameplay.

The engine currently runs as a console application.

### Implemented Systems

- Engine service management
- Basic execution time profiling
- Console logging
- Non-blocking Windows console input
- Console command registration
- Typed command argument parsing
- Automatically generated command usage and help information

Windows is currently the only implemented platform, although platform-specific systems are intended to be separated from their platform-independent counterparts where practical.

## Building

### Requirements

- CMake 3.20 or newer
- A C++20-compatible compiler and standard library
- Windows
- Visual Studio with MSVC (current development environment)

The repository can be opened directly as a CMake project in Visual Studio.

Alternatively, from a configured development command prompt:

```sh
cmake -S . -B out/build
cmake --build out/build --config Debug
```

The current build target is `engine`.

## Engine Architecture

### Modules

The top-level [CMakeLists.txt](./CMakeLists.txt) is responsible for including the individual project modules.

Currently, the only module is the engine itself. Additional modules, such as asset processing tools or an editor, may be added as development progresses.

Each module is intended to have its own CMakeLists file and, where applicable, its own entry point.

### Services

The [service system](./engine/include/Core/servicing.h) is intended for engine-level systems that require periodic execution but are not themselves tickable game objects.

Services support:

- Registration and unregistration
- Unique service IDs
- Starting and stopping
- Ownership through the service registry
- Automatic command registration
- Recording the duration of their most recent execution

The engine's main loop is currently responsible for servicing all active services.

Examples of potential services include console input, window servicing, rendering, and the gameplay ticking system itself.

### Time Profiling

The [StopWatch](./engine/include/Core/timeProfiling.h) utility provides basic elapsed-time measurements using `std::chrono::steady_clock`.

It is currently used to measure service execution duration.

### Console IO

The [console system](./engine/include/ConsoleIO/console.h) separates command registration and parsing from platform-specific input handling.

The current [Windows implementation](./engine/src/ConsoleIO/Windows/winConsole.cpp) polls keyboard input without blocking the engine's main loop.

#### Logging

The [logging system](./engine/include/ConsoleIO/logging.h) supports timestamped messages and formatted output using `std::format`.

Available severity levels:

- INFO
- WARNING_LOW
- WARNING_MEDIUM
- WARNING_HIGH
- ERROR_LOW
- ERROR_MEDIUM
- ERROR_HIGH
- ERROR_CRITICAL

#### Commands

Commands can be registered by services or other engine systems.

Each command defines:

- A command base
- A description
- Parameter definitions
- A callback

Parameters define their name, description, data type, whether they are optional, and whether they accept a list of values.

Required parameters must precede optional parameters.

#### Parameter Types

| Type | Description |
| --- | --- |
| FLOAT | Single-precision floating-point number |
| DOUBLE | Double-precision floating-point number |
| BYTE | Signed 8-bit integer |
| UBYTE | Unsigned 8-bit integer |
| HALFWORD | Signed 16-bit integer |
| UHALFWORD | Unsigned 16-bit integer |
| INT | Signed 32-bit integer |
| UINT | Unsigned 32-bit integer |
| LONG | Signed 64-bit integer |
| ULONG | Unsigned 64-bit integer |
| ENUM | One of a defined set of options |
| STRING | Double-quoted text |

Lists are enclosed in parentheses, with individual values separated by commas. Whitespace between list elements is optional.

Enum options are case-sensitive and are represented internally as zero-based indices.

#### Example Commands

```text
help
help 1
math (1,2,3)
math (1, 2, 3) Multiplication
```

The `help` command provides access to automatically generated command documentation.

The `math` command is currently used to demonstrate and test the command parser. It accepts a list of floating-point values and an optional operation.

#### Command Argument Storage

Command values are stored using `std::variant`.

Parsed arguments contain either a single value or a list of values, along with the corresponding parameter name.

Callbacks receive their arguments through a `std::span`.

The `EDataType` enumeration corresponds directly to the alternatives in `CommandValue`, allowing arguments to be unpacked using their declared command data type.

For example:

```cpp
auto value = unpackCommandArgument<EDataType::UINT>(arg);

auto values = unpackCommandArgumentList<EDataType::FLOAT>(arg);
```

The ordering of `EDataType` and `CommandValue` must remain synchronized.

#### Current Limitations

- Windows console input uses a restricted character whitelist.
- Advanced console editing and navigation are not implemented.
- Escaped quotation marks are not supported.
- Nested parameter lists are not supported.
- Excess command arguments are currently ignored.

## Repository Structure

```text
customEngineTryTwo/
├── CMakeLists.txt
├── engine/
│   ├── CMakeLists.txt
│   ├── engineMain.cpp
│   ├── include/
│   │   ├── Core/
│   │   └── ConsoleIO/
│   │       └── Windows/
│   └── src/
│       ├── Core/
│       └── ConsoleIO/
│           └── Windows/
├── devnotes.md
├── README.md
├── LICENSE
└── .gitignore
```

## Development Roadmap

- [x] Initial project structure
- [x] Basic engine service system
- [x] Basic console input and output
- [x] Console command system
- [ ] Window management
- [ ] Basic rendering of hard-coded geometry
- [ ] Gameplay ticking system
- [ ] Input system
- [ ] Camera controls
- [ ] Asset management
- [ ] Loading geometry from assets
- [ ] Collision detection
- [ ] Basic platforming game
- [ ] Potential editor

The roadmap is subject to change as the engine develops.

## Developer Notes

Development history, active TODOs, and additional planning can be found in [devnotes.md](./devnotes.md).

## License

This project is licensed under the [MIT License](./LICENSE).
