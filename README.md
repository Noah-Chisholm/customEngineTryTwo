
# customEngineTryTwo

A custom game engine developed from scratch as a personal learning project, focused on understanding rendering, engine architecture, and the underlying systems that power game engines through incremental, hands-on development.

## Current Status

The project is in early development. The initial Direct3D 11 rendering path clears and presents a solid background color; development is moving toward hardcoded geometry tests.

The engine currently runs as a console application with a separate native Win32 desktop window.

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
- Initial native window service and non-blocking Win32 message processing
- Enum-based flag sets and automatic bit-mask enum generation
- Direct3D 11 device, swap chain and solid-color rendering test
- Vector, scale, Euler rotation, quaternion, transformation and color math types
- Dependency-aware deferred service initialization and ordered shutdown
- Multiline console input, basic cursor editing and Ctrl+C shutdown

Windows is currently the only implemented platform, although platform-specific systems are intended to be separated from their platform-independent counterparts where practical.

## Building

### Requirements

- CMake 3.20 or newer
- A C++20-compatible compiler and standard library
- Windows with the Direct3D 11 and DXGI SDK libraries and Direct3D debug layer (currently requested unconditionally)
- Visual Studio with MSVC (current development environment)

The repository can be opened directly as a CMake project in Visual Studio.

Alternatively, from a configured development command prompt:

```sh
cmake -S . -B out/build
cmake --build out/build --config Debug
```

The primary build target is `engine`. CMake enables `/Zc:preprocessor` under MSVC for conforming variadic macro expansion used by `FlagSetEnum`.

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

- `startEngine()` queues the console, main window and Direct3D 11 renderer services, requests that they start, then runs the service loop. Failed queue registration raises a runtime exception; native resource initialization is deferred.
- `requestShutDown()` signals a shutdown request and notifies services through their `startShutDown()` hooks. Repeated requests are ignored.
- `shutDownEngine()` performs final shutdown. During normal execution, it runs after the current service pass returns. Direct shutdown must not be called from active service or command execution.

The `exit` command and the main window's close request both request shutdown. Deferring final cleanup keeps the console and its commands alive until the parser and service execution have returned. The entry point also attempts cleanup on standard C++ exceptions; exceptions raised by cleanup itself are not yet comprehensively handled.

### Services

The [service system](./engine/include/Core/servicing.h) is intended for engine-level systems that require periodic execution but are not themselves tickable game objects.

Services support:

- Queued registration and dependency-aware construction (individual unregistration is currently disabled)
- Named service IDs using `Core::StringID`, with duplicate identifier rejection
- Starting and stopping
- Ownership through the service registry
- Automatic command registration
- Shutdown preparation through `startShutDown()` and final cleanup through `shutDown()`
- Recording the duration of their most recent execution (initialized to zero)

The service registry owns derived services through `std::unique_ptr<Service>`. A virtual base destructor ensures correct polymorphic destruction. Duplicate registration returns an uninitialized StringID and sets the output pointer to null.

The engine's main loop is currently responsible for servicing all active services.

Console input, window servicing and Direct3D 11 rendering are implemented services. `queueRegisterService()` accepts startup and shutdown dependency IDs. The registry calls `construct()` after startup dependencies are constructed; only constructed, running, non-destructed services execute. Missing startup dependencies are retried up to 1000 attempts. Typed lookup uses `getServiceByID<T>()` and `dynamic_cast`.

The renderer starts after the main window, and the main window waits for renderer shutdown before destroying its native resources. Shutdown dependency cycles are not detected, and failed or partially initialized services still need more robust cleanup. A gameplay ticking service remains a future possibility.

### String Identification

[Core::StringID](./engine/include/Core/stringID.h) stores a 64-bit identifier and retains original strings in a shared registry. It uses case-sensitive FNV-1a hashing with a custom offset basis of `1657729940568214861` and the standard 64-bit FNV prime of `1099511628211`.

When an identifier is already registered, the original text is compared. Identical text reuses the identifier; differing text is resolved by linear probing until an available identifier or matching string is found. Zero is reserved for uninitialized identifiers, including during unsigned wraparound. `isInitilized()` reports whether an identifier is nonzero, and `getString()` performs a non-inserting lookup.

The registry retains strings for the lifetime of the program. Resolved identifiers can depend on registration order when collisions occur, so they should not be treated as persistent serialized identities across independent runs. Compile-time hashing is not an intended feature of this implementation.

### Time Profiling

The [StopWatch](./engine/include/Core/timeProfiling.h) utility provides basic elapsed-time measurements using `std::chrono::steady_clock`.

It is currently used to measure service execution duration, represented by `StopWatch::TimeMs` (`std::chrono::milliseconds`).

### Core Utilities

[Core::String](./engine/include/Core/string.h) provides mutating and non-mutating string trimming functions and numeric conversion using `std::from_chars`. Conversion requires complete consumption of the supplied text; trimming is performed separately when necessary.

[Core::Math](./engine/include/Core/math.h) provides floating-point comparisons, angle and interpolation utilities, and float/double vector, scale, rotation, quaternion and transformation types. `SFloat3` and `SFloat4` use CRTP to share component operations while preserving derived types. Positions use the same three-component vector type as directions. Rotations and colors use composition where invariants need to be enforced.

`SRGB` and `SRGBA` represent normalized linear colors with validated channels; `SsRGBA` represents byte-encoded sRGB color with linear alpha. The library includes color conversion and blending, quaternion rotation and interpolation, and translation/rotation/scale transformations. These types are not yet a complete rendering matrix or scene system; arbitrary nonuniform-scale transform composition can require shear that TRS cannot represent.

[Core::FlagSet](./engine/include/Core/flagSet.h) stores enum flags using their underlying integer type and provides single-flag and initializer-list construction, raw mask access, membership queries, addition, removal, toggling and clearing. `FlagSetEnum(Name, A, B, ...)` generates a scoped enum with one bit per entry for 1–64 entries, selecting `uint8_t`, `uint16_t`, `uint32_t` or `uint64_t` as needed. Membership queries assume individual bit masks; the macro does not generate native platform constants.

### Window Management

[Display::Window](./engine/include/Display/window.h) is the platform-independent window service interface. [Display::Windows::WinWindow](./engine/include/Display/Windows/winWindow.h) implements it using Win32. Startup creates and shows one standard desktop window. Descriptive class, window and extended window style flags are translated to native `CS_*`, `WS_*` and `WS_EX_*` masks.

The window procedure receives instance data through `WM_NCCREATE` and stores it in `GWLP_USERDATA`; `WM_NCDESTROY` clears that association synchronously. Copying and moving the window object are disabled to preserve its address. The service polls `PeekMessageW`, handles thread-level `WM_QUIT`, and translates and dispatches other messages. `WM_CLOSE` is queued and consumed by the engine rather than allowing default immediate destruction. Other messages generally use `DefWindowProcW`.

Shutdown preparation disables queuing and the window, and stops the service. Final shutdown destroys the window, resets its handle and unregisters the class. Failed window creation attempts to unregister the class before throwing.

The implementation is intentionally single-window and single-threaded. Gameplay input, resize-dependent rendering resources and general-purpose event translation are not implemented. Deferred messages must not retain pointers to temporary Win32 data. Native cleanup return values are not currently checked, and broader exception-safe ownership remains a future consideration.

### Rendering

[Direct3D11Renderer](./engine/include/Display/Rendering/Windows/Direct3D11.h) is a Windows rendering service. It creates a hardware Direct3D 11 device and immediate context, obtains the DXGI adapter and factory, and creates a two-buffer windowed flip-discard swap chain for the main window. The swap chain uses `DXGI_FORMAT_R8G8B8A8_UNORM` with an explicit sRGB render target view so linear colors are encoded for display.

The current test clears the render target and calls `Present(0, 0)`, checking the returned HRESULT. COM smart pointers own the resources; allocation and deallocation are separate from the service's start/stop hooks. Final cleanup clears context state, releases the target and swap chain, flushes the context and releases remaining interfaces.

No geometry, shaders, camera, depth buffer, mesh representation or asset loading is implemented yet. Runtime resizing and display-mode reconfiguration remain future work.

### Console IO

The [console system](./engine/include/ConsoleIO/console.h) separates command registration and parsing from platform-specific input handling.

The current [Windows implementation](./engine/src/ConsoleIO/Windows/winConsole.cpp) polls keyboard input without blocking the engine's main loop. It supports backspace, left/right cursor movement, multiline buffers and wrapped-line redraw. Redraw sequences are assembled before output to reduce flicker. Processed console input is disabled so Ctrl+C can request controlled engine shutdown.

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
switchRendererMode solidBGFillTest
setSolidBGFillTestColor 0.5 0.2 0.1
exit
```

The `help` command provides access to automatically generated command documentation.

The `math` command is used to demonstrate and test the command parser. It accepts a list of floating-point values and an optional case-sensitive operation: Addition (default), Multiplication, Subtraction, or Division. A zero divisor produces `Result = NaN`.

`switchRendererMode solidBGFillTest` selects the only implemented rendering test. `setSolidBGFillTestColor` accepts up to three optional linear RGB channels (default zero), clamped to [0, 1].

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

- Windows console input uses printable-character classification and handles extended key prefixes; advanced editing, history and autocomplete are not implemented.
- Multiline cursor positioning and redraw around logging need further validation.
- Escaped quotation marks are not supported.
- Nested parameter lists are not supported.
- Excess command arguments are currently ignored.
- Command registry changes and service unregistration during active execution require careful lifetime management.
- The current execution loop and registries are single-threaded; shutdown cycle detection and broader exception-safe cleanup remain future considerations.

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
│   │   ├── ConsoleIO/
│   │   │   └── Windows/
│   │   └── Display/
│   │       ├── Windows/
│   │       └── Rendering/Windows/
│   └── src/
│       ├── Core/
│       ├── ConsoleIO/
│       │   └── Windows/
│       └── Display/
│           ├── Windows/
│           └── Rendering/Windows/
├── HashingExperiments/
│   ├── CMakeLists.txt
│   └── HashingExperimentsMain.cpp
├── devnotes.md
├── aiSuggestions.md
├── TODO.md
├── closedTODOs.md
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
- [x] Initial native window management
- [x] Enum flag utilities
- [x] Initial Direct3D 11 solid-color rendering
- [ ] Hardcoded triangle rendering with editable positions and vertex colors
- [ ] Hardcoded 3D geometry and camera
- [ ] Gameplay ticking system
- [ ] Input system
- [ ] Camera controls
- [ ] Reusable mesh representation and instances referencing shared hardcoded geometry
- [ ] Asset management
- [ ] Loading geometry from assets
- [ ] Collision detection
- [ ] Basic platforming game
- [ ] Potential editor

The roadmap is subject to change as the engine develops.

## Developer Notes

See [development history](./devnotes.md), [active TODOs and timeline](./TODO.md), [AI suggestions](./aiSuggestions.md), and [completed tasks and suggestions](./closedTODOs.md).

## License

This project is licensed under the [MIT License](./LICENSE).
