
# customEngineTryTwo

A custom game engine developed from scratch as a personal learning project, focused on understanding rendering, engine architecture, and the underlying systems that power game engines through incremental, hands-on development.

## Current Status

The project is in early development. Development is currently focused on implementing the foundational systems of the engine before moving on to rendering and gameplay.

The engine currently runs as a console application.

### Implemented Systems

- Static engine lifecycle and two-phase shutdown
- Engine service management with named identifiers and duplicate registration checks
- Case-sensitive, collision-resolving StringIDs
- Basic execution time profiling
- Console logging
- Non-blocking Windows console input
- Console command registration
- Typed command argument parsing
- Automatically generated command usage and help information
- General-purpose string and floating-point comparison utilities
- Standalone hashing experimentation utility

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

The primary build target is `engine`.

### Optional development tools

The `hashingExperiments` target is configured but excluded from the default build through `EXCLUDE_FROM_ALL`. To build it explicitly:

```sh
cmake --build out/build --config Debug --target hashingExperiments
```

## Engine Architecture

### Modules

The top-level [CMakeLists.txt](./CMakeLists.txt) is responsible for including the individual project modules.

There are two modules: `engine`, the main executable, and `HashingExperiments`, a standalone development utility. Additional modules, such as asset processing tools or an editor, may be added as development progresses.

Each module is intended to have its own CMakeLists file and, where applicable, its own entry point.

### Engine Lifecycle

The [Engine class](./engine/include/Core/engine.h) manages execution through static functions and cannot be instantiated. The application entry point calls `startEngine()`, handles standard C++ exceptions, and returns a success or failure exit code.

- `startEngine()` registers and starts the console service, then runs the service loop. Failed console registration raises a runtime exception.
- `requestShutDown()` signals a shutdown request and notifies services through their `startShutDown()` hooks. Repeated requests are ignored.
- `shutDownEngine()` performs final shutdown. During normal execution, it runs after the current service pass returns. Direct shutdown must not be called from active service or command execution.

The `exit` command requests shutdown. Deferring final cleanup keeps the console and its commands alive until the parser and service execution have returned. The entry point also attempts cleanup on standard C++ exceptions; exceptions raised by cleanup itself are not yet comprehensively handled.

### Services

The [service system](./engine/include/Core/servicing.h) is intended for engine-level systems that require periodic execution but are not themselves tickable game objects.

Services support:

- Registration and unregistration
- Named service IDs using `Core::StringID`, with duplicate identifier rejection
- Starting and stopping
- Ownership through the service registry
- Automatic command registration
- Shutdown preparation through `startShutDown()` and final cleanup through `shutDown()`
- Recording the duration of their most recent execution (initialized to zero)

The service registry owns derived services through `std::unique_ptr<Service>`. A virtual base destructor ensures correct polymorphic destruction. Duplicate registration returns an uninitialized StringID and sets the output pointer to null.

The engine's main loop is currently responsible for servicing all active services.

Examples of potential services include console input, window servicing, rendering, and the gameplay ticking system itself.

### String Identification

[Core::StringID](./engine/include/Core/stringID.h) stores a 64-bit identifier and retains original strings in a shared registry. It uses case-sensitive FNV-1a hashing with a custom offset basis of `1657729940568214861` and the standard 64-bit FNV prime of `1099511628211`.

When an identifier is already registered, the original text is compared. Identical text reuses the identifier; differing text is resolved by linear probing until an available identifier or matching string is found. Zero is reserved for uninitialized identifiers, including during unsigned wraparound. `isInitilized()` reports whether an identifier is nonzero, and `getString()` performs a non-inserting lookup.

The registry retains strings for the lifetime of the program. Resolved identifiers can depend on registration order when collisions occur, so they should not be treated as persistent serialized identities across independent runs. Compile-time hashing is not an intended feature of this implementation.

### Time Profiling

The [StopWatch](./engine/include/Core/timeProfiling.h) utility provides basic elapsed-time measurements using `std::chrono::steady_clock`.

It is currently used to measure service execution duration, represented by `StopWatch::TimeMs` (`std::chrono::milliseconds`).

### Core Utilities

[Core::String](./engine/include/Core/string.h) provides mutating and non-mutating string trimming functions and numeric conversion using `std::from_chars`. Conversion requires complete consumption of the supplied text; trimming is performed separately when necessary.

[Core::Math](./engine/include/Core/math.h) provides `floatingPointEqual()` for absolute-tolerance comparisons and `nearlyEqual()` for combined absolute and relative tolerances, constrained to floating-point types.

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

Command-specific types and helper functions are defined in [ConsoleIO::Command](./engine/include/ConsoleIO/commands.h). Services can register associated commands through the console system.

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
math (10,2,3) Subtraction
math (10,2) Division
exit
```

The `help` command provides access to automatically generated command documentation.

The `math` command is used to demonstrate and test the command parser. It accepts a list of floating-point values and an optional case-sensitive operation: Addition (default), Multiplication, Subtraction, or Division. A zero divisor produces `Result = NaN`.

The `exit` command requests controlled engine shutdown.

#### Command Argument Storage

Command values are stored using `std::variant`.

Parsed arguments contain either a single value or a list of values, along with the corresponding parameter name.

Callbacks receive their arguments through a `std::span`.

The `EDataType` enumeration corresponds directly to the alternatives in `CommandValue`, allowing arguments to be unpacked using their declared command data type.

For example:

```cpp
using namespace ConsoleIO::Command;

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
- Command registry changes and service unregistration during active execution require careful lifetime management.
- The current execution loop and registries are single-threaded; dependency-aware shutdown and broader exception-safe cleanup remain future considerations.

## Development Utilities

[HashingExperiments](./HashingExperiments/) is a standalone program for generating FNV offset bases, manually hashing strings, and testing the custom offset basis against generated strings. Its collision test enumerates lowercase and uppercase English-letter strings, tracks previously encountered hashes in an unordered set, and reports progress and repeated hashes. It is an experiment, not a guarantee that collisions cannot occur or a test of the engine's collision-resolution logic.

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
├── HashingExperiments/
│   ├── CMakeLists.txt
│   └── HashingExperimentsMain.cpp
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
- [x] String identification system
- [x] Controlled engine shutdown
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

Development history, active TODOs, AI suggestions, and additional planning can be found in [devnotes.md](./devnotes.md).

## License

This project is licensed under the [MIT License](./LICENSE).
