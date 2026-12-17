# Developer notes and log


## 12/16–17/2026

I started working on native window handling before rendering. I brought back the FlagSet helper from my first engine attempt and expanded it with automatic enum generation.

### FlagSet

I wanted descriptive engine-side flags without manually assigning each bit. I generated a set of macros that supports 1–64 enumerators, assigns successive powers of two, and selects the smallest suitable unsigned integer type. The maximum shift is 63. I kept the flag container separate from the enum generation so it can also work with existing bit-mask enums.

MSVC's traditional preprocessor did not expand the variadic argument forwarding as intended. I enabled /Zc:preprocessor in the top-level CMake configuration. IntelliSense still showed incorrect expansion when examining the header in isolation, but the compiler configuration for the actual translation units included the flag. I also added a single-enumerator constructor after attempting to pass a flag directly to the initializer-list constructor produced a compilation error.

### Native Window Service

I created a Display::Window base service and a Windows-specific WinWindow implementation. I wanted the native class, standard window and extended window styles to have descriptive names, including options exposed for completeness, while translating them to the actual Windows constants rather than depending on the engine enum values matching Win32.

I learned that calling a virtual creation function from the base constructor does not dispatch to the derived implementation. I moved window creation into the derived constructor and removed the redundant base call.

The engine now registers a main window service after the console. It registers a window class, creates a standard desktop window and shows it. The message pump uses PeekMessageW so it does not block the service loop.

### Message Handling and Shutdown

I initially expected the additional data passed to CreateWindowExW to be available automatically through GWLP_USERDATA. Instead, the window procedure needs to extract it from CREATESTRUCTW during WM_NCCREATE and explicitly store it. Some messages, such as WM_GETMINMAXINFO, can arrive before that association is established. I also learned that WM_QUIT is a thread message and must be handled in the message pump rather than the window procedure.

I wanted to defer engine events while allowing Windows to handle messages that require immediate processing. WM_CLOSE now queues a close request and returns zero, preventing default destruction before the engine can perform its shutdown. WM_NCDESTROY clears the stored pointer immediately instead of queuing that operation. I corrected the null-pointer check order and disabled copying and moving the window object because the native window retains an address associated with it.

During shutdown I disable message queuing, disable the window and stop the service. Final cleanup destroys the window before unregistering the class. Disabling the window can generate WM_CANCELMODE, which can be handled by the default procedure. Failed window creation now attempts to unregister the class before throwing. I am not implementing retries for failed destruction during final process shutdown; diagnostic logging can be considered later.

For now I intend to have one window and one class. I am keeping broader resource ownership improvements and multiple-window support out of this checkpoint. The next major step is rendering; general input handling and rendering-specific window events are still to come.

## 12/15/2026

I ended up spending another day on the foundational systems rather than moving on to rendering. I implemented StringID, reorganized the existing utilities, and added a controlled way to shut down the engine.

### StringID and Hashing Experiments

I wanted a way to identify things by name without storing and comparing an entire string in every object. The first use is engine services. I took inspiration from Unreal's FName, but decided to keep my implementation case-sensitive and use a 64-bit FNV-1a hash.

I spent some time investigating how FNV offset bases are generated and made a separate HashingExperiments module. I generated my own offset basis (1657729940568214861) and kept the standard prime (1099511628211). The utility can generate offsets, hash individual strings, and test for collisions. I ran an experiment against 100 million distinct generated strings and didn't encounter a collision. That doesn't prove the hash is collision-free, and the experiment doesn't test the engine's collision resolution.

Originally I considered throwing on a collision, then using an extra collision index. I decided to use linear probing instead so I could keep StringID's eight-byte representation. The registry compares the original strings; repeated strings reuse their identifiers, and differing strings probe successive identifiers. Zero is reserved for uninitialized IDs. I ran into variable shadowing and a failure to retain the resolved ID in the initial version, which I corrected by returning the resolved identifier from the registration function. I also made string retrieval const-correct and non-inserting and added an initialization check.

The registry retains the original strings, and resolved IDs may depend on registration order if collisions occur. I'll need to consider that when implementing persistent project or asset data. Compile-time hashing is not something I intend to support.

I also cleaned up the experiment's naming, output formatting, progress calculation, and collision reporting. It continues after a collision now, and CMake excludes it from the default build while leaving it available as an explicit target.

### Services and Engine Lifecycle

I migrated services from sequential IDs to named StringIDs and added duplicate detection. Failed duplicate registration returns an uninitialized ID and nulls the supplied pointer. I added a virtual Service destructor because the registry owns derived objects through unique pointers to the base class, and initialized the execution duration to zero.

I moved the main loop into a dedicated static Engine class rather than having a constructor enter a blocking loop. The entry point now handles standard C++ exceptions and returns an appropriate process exit code. Startup checks that the console was registered successfully.

### Shutdown

I added the exit command, but my initial shutdown implementation destroyed the command registry and the console while its command parser was still executing. When the callback returned, the parser was accessing a destroyed object. I saw invalid parser state values, string length exceptions, and a Windows access violation.

This was a useful lesson about object lifetime: unique pointers correctly destroy objects, but that doesn't mean I'm destroying them at a safe point. I separated shutdown into a request phase and a cleanup phase. A request notifies services through startShutDown(); the console stops the parser and service. The actual cleanup happens after the service execution pass returns, at which point the command registry and owned services can be destroyed.

I also corrected a shutdown guard that was accidentally preventing final shutdown after a request. The entry point attempts the two shutdown phases when catching a standard exception. Direct shutdown still needs to be called only at a safe point, and cleanup failures will need further consideration later.

### Code Organization and Math

I separated command-specific types and implementation into ConsoleIO::Command, moved string manipulation and conversion into Core::String, and moved logging, character classification and time measurement types to their associated scopes. The const trimming overloads return the modified string, and numeric conversion uses from_chars without implicit trimming. I added absolute and relative floating-point comparison utilities under Core::Math.

The math command now initializes subtraction with the first supplied value. I added a zero-divisor check, initially using a floating-point tolerance but changing it to an exact zero comparison so that small nonzero divisors aren't rejected.

### Development Process

I made a commit for the main implementation before finishing follow-up corrections. I still tend to implement most of the simpler AI review suggestions, which can delay a checkpoint. I want to limit normal reviews to an initial review, a follow-up, and a final verification of blocking problems. Other suggestions can go into AI Suggestions for later.

I also want completion dates to indicate that a checked-off task has been reviewed and acknowledged. Documentation should be updated when the checkpoint is finished rather than during the review cycle. I want to keep moving toward window management and rendering instead of continuously refining the console and utilities.

## 12/14/2026

I got a little excited about finishing the console system today and forgot to write a dev log entry before getting started. I also ended up putting most of today's work into one large commit, which is something I want to get better about.

Today I got the first iteration of the service system and the console command system implemented.

### Services

I decided to implement a service system for things that need to be ticked but aren't necessarily tickable game objects. For instance, the ticking system itself would probably be a service.

The first practical use for this is the console. I wanted to be able to receive console input without blocking the main engine loop, which will eventually also need to handle rendering, window messages, gameplay ticking, etc.

The service system owns its registered services through a vector of unique pointers. Services have IDs and can be registered, unregistered, started, and stopped.

Services can also define commands that will automatically be registered when the service itself is registered. Commands don't necessarily have to belong to a service though.

I also implemented a basic stopwatch using std::chrono so that I can measure how long individual service executions take.

### Console IO and Logging

I implemented a logging system that supports several different levels of warnings and errors, along with timestamps and formatted strings.

The console implementation is split into a platform-independent console class and a Windows-specific implementation. Eventually, if I decide to support other platforms, I should be able to implement their console input without having to rewrite the command parser.

Currently the Windows console uses _kbhit() and _getch() to poll for input without blocking.

### Console Commands

This ended up being where I spent most of my time today.

Commands can define their own parameters, including their data types, whether they are optional, and whether they accept a list of values.

I decided to require all optional parameters to be at the end of a command's parameter list. Originally I considered automatically reordering them, but that could cause issues with how the command developer expects the arguments to be ordered, so instead an invalid command registration is rejected.

I also implemented functions for generating usage strings, help strings, and debug dumps from the command's definitions.

The parser is implemented as a state machine. It uses position counters rather than repeatedly removing characters from the input strings.

There were quite a few issues to work through, especially with whitespace, lists, quoted strings, resetting the parser between commands, and handling failed conversions.

I ended up using std::from_chars for converting numeric values because it supports the different numeric types, checks for overflow, and doesn't require exceptions for invalid input.

### Command Argument Types

I decided to use std::variant for storing command arguments.

An argument can either be a single CommandValue or a vector of CommandValues. These are wrapped in an SCommandArgument which also contains the name of the parameter.

The arguments are passed to the command callback using a span.

I ran into an interesting issue with std::variant because I wanted enum values to be stored as arrIdx, which is an alias for size_t. On my current platform that is also the same underlying type as uint64.

I originally thought that the aliases would be treated as separate types, but that isn't the case. std::variant does allow duplicate types though, they just need to be accessed by index rather than type.

This resulted in me changing the argument unpacking functions to use EDataType as a template parameter. The values of EDataType now correspond to the indices of the CommandValue variant.

This means I can unpack a parameter based on the data type that I registered it with rather than needing to know the corresponding C++ type or variant index.

Enum options are stored using spans of string views, with the actual options being defined in static arrays so that they remain valid after command registration.

### Example Commands

I implemented a help command that displays the registered commands in pages. The information is generated from the command definitions, so I shouldn't need to manually maintain a separate help screen.

I also implemented a math command to test the parser. It takes a list of floats and an optional enum defining which mathematical operation to perform.

I deliberately left the description of the math command empty to test the registration warning.

### Development Process

I have still been using AI quite a bit, but generally more for researching how to do things, explaining STL functionality, reviewing my code, and helping debug issues.

I did eventually have it implement a collection of fixes to the command parser after going through several rounds of reviewing and fixing bugs myself.

I still want to keep the actual development primarily in my hands because the point of this project is to learn how these systems work.

I think the console is far enough along for now that I can start considering window management and rendering. There are still things that I want to improve about the console, but I don't want to get stuck trying to make every system perfect before moving on to the next one.

## 12/13/2026

Starting the project, I have started with a new CMAKE project, in visual studio, hopefully I will let the AI write less code this time, and more use it for research.
Currently it is set up in such a way that I can have multiple modules. There is a top level [CMakeLists](./CMakeLists.txt) which will combine each module as needed.
I plan on having the modules be seperated in such a way that they each have an entry point. Module one is engine, another module if we take inspiration from the last attempt
was a model importer script. I added a [.gitignore](./.gitignore) which currently lists the .vs folder and the out folder. There is [this file](./devnotes.md).
Which is where I will, hopefully, keep up to date notes, we'll see no promises. I've considered starting a channel YouTube and/or Twitch so that I can gain a community to maybe keep my
resolve up but we'll see. I've for now, included an [MIT license](./LICENSE) because if I do want to keep this going and make something out of it eventually I'll need legal protections.
I'll also attempt to keep an up to date [README](./README.md) which will describe the project at a high level overview and get into lower overviews of indivual systems, and conventions
I plan on following. Currently since there is nothing, it contains the default value of the description for the repo. Which that reminds me this project will use the a [GitHub repository](https://github.com/Noah-Chisholm/customEngineTryTwo)
for version managment. The first module is the engine itself currently it has a [CMake file](./CMakeLists.txt) set up to use the include directory recursively as the include directory.
And to recursively link against the .cpp files in src, using the toplevel [engineMain file](./engineMain.cpp) as the entry which will likely be simplified to call a startEngine function.
For now it is hello world.
	
## AI Suggestions

This section contains bugs, potential issues, and improvements identified by AI during code reviews.

These are suggestions rather than planned development tasks. Items can be moved into the Active TODOs section if I decide to address them.

Completion dates indicate that the implementation has been reviewed and acknowledged, not necessarily independently built or runtime-tested.

### Identified Bugs

- [x] **Service destructor** - Completed 12/15/2026
    - Derived services were owned through `std::unique_ptr<Service>` without a virtual base destructor.
    - Added a public virtual defaulted destructor to `Core::Service`.

- [x] **Math command subtraction** - Completed 12/15/2026
    - Previously subtracted every supplied value from zero.
    - Now initializes from the first value; `math (10,2,3) Subtraction` should produce 5.

- [x] **Math command division by zero** - Completed 12/15/2026
    - Added exact zero-divisor detection and early return with a NaN result message, avoiding tolerance-based rejection of small nonzero divisors.

### Window Management

- [x] Correct window creation dispatch. - Completed 12/17/2026
    - Creation occurs in the derived constructor; removed the redundant base constructor call.
- [x] Associate native window data with the service. - Completed 12/17/2026
    - Store the creation data in GWLP_USERDATA during WM_NCCREATE, allow early WM_GETMINMAXINFO, and clear the association synchronously during WM_NCDESTROY.
- [x] Defer window close to engine shutdown. - Completed 12/17/2026
    - Handle WM_QUIT in the message pump and consume WM_CLOSE after queuing it instead of allowing default immediate destruction.
- [x] Correct native cleanup order and creation failure cleanup. - Completed 12/17/2026
    - Destroy the window before unregistering its class; attempt class unregistration if creation fails.
- [x] Preserve window object address and correct pointer validation. - Completed 12/17/2026
    - Deleted copy and move operations, restored short-circuit null checking, used explicit Unicode APIs and suppressed warnings for expected shutdown messages.
- [ ] Consider diagnostic logging for failed native cleanup calls; retries are not required for the current final shutdown design.
- [ ] Consider RAII ownership for native resources if service registration or cleanup becomes more complex.
- [ ] Copy transient message payloads before deferring them when input handling expands.
- [ ] Consider checking GWLP_USERDATA assignment failures and preserving the original native creation error code.

### FlagSet

- [x] Correct single-flag construction and macro configuration. - Completed 12/17/2026
    - Added an enum-value constructor and enabled the conforming MSVC preprocessor; removed duplicate pragma and accidental region text.
- [ ] Document the 1–64 enumerator range and individual-bit-mask assumptions.
- [ ] Consider duplicate entries in hasExactlyOneFlagOf and tests for each underlying type boundary.

### Console IO Improvements

- [ ] Add support for backspace and basic console input editing.
- [ ] Properly consume extended keyboard input sequences from `_getch()`.
- [ ] Add support for escaped quotation marks in string parameters.
- [ ] Improve diagnostics for malformed quotations and lists.
- [ ] Implement collected parameter dumping in the command parser diagnostics.
- [ ] Consider adding command history and autocomplete at some point.

### Architecture and Safety

- [ ] Add compile-time assertions to ensure that EDataType and CommandValue remain synchronized.
- [ ] Consider catching callback exceptions so that an individual command cannot unexpectedly terminate the engine.
- [ ] Review the lifetime of commands registered by services.
    - Unregistering a service may leave commands containing callbacks that reference the destroyed service.
- [ ] Review command registry modifications during command execution.
    - Adding or replacing commands from a callback could invalidate references to registered commands.
- [x] Initialize service execution duration before the service's first execution. - Completed 12/15/2026
    - Value-initialized `lastDuration`.
- [x] Prevent duplicate service identifiers. - Completed 12/15/2026
    - Rejects duplicate StringIDs, returns an uninitialized identifier and nulls the output pointer.
- [ ] Consider deferred service unregistration to prevent destruction of active services.
- [ ] Review registration exception safety, including partially registered callbacks and output pointers.

### Engine Loop

- [x] Implement a controlled way to shut down the engine. - Completed 12/15/2026
    - Added the static Engine class, exit command and two-phase shutdown. Services prepare to stop before final destruction after the active service pass.
    - Corrected the original use-after-free and the subsequent shutdown guard regression.
- [x] Handle failed console registration at engine startup. - Completed 12/15/2026
    - Throws a runtime exception rather than entering the loop without a successfully registered console.
- [ ] Improve exception-safe shutdown as more services are introduced.
    - The entry point attempts cleanup on standard exceptions; consider exceptions from cleanup hooks, safe direct shutdown boundaries and dependency-aware shutdown ordering.
- [ ] Consider whether service intervals should eventually be based on elapsed time rather than the number of main loop iterations.
- [ ] Review CPU usage from the unrestricted main loop once additional services are introduced.

### Code Organization

- [x] Consider moving general string manipulation and numeric conversion utilities out of the logging system. - Completed 12/15/2026
    - Moved these functions to dedicated Core::String files.
- [ ] Consider extracting repeated parser diagnostic logging into a dedicated function.
- [x] Consider separating command-specific types from the general-purpose typing header as the engine grows. - Completed 12/15/2026
    - Moved types and implementations to ConsoleIO::Command and aligned the source and header directories.
- [ ] Consider distinct names for mutating and non-mutating trim functions, since overload selection depends on constness.
- [ ] Periodically review direct standard library header dependencies.

### StringID

- [x] Resolve collisions without terminating the engine. - Completed 12/15/2026
    - Linear probing reuses identical strings and resolves different strings to distinct IDs; zero is reserved, including during wraparound.
- [x] Prevent StringID lookup from modifying the registry. - Completed 12/15/2026
    - `getString()` uses a const non-inserting lookup and returns an empty view for missing IDs.
- [ ] Consider serialization of original strings or string tables rather than relying on order-dependent resolved IDs.
- [ ] Revisit registry memory usage and synchronization if larger systems or concurrent registration are introduced.

### Development Utilities

- [x] Exclude hashing experiments from the default build. - Completed 12/15/2026
    - Added CMake `EXCLUDE_FROM_ALL`.
- [x] Correct experiment naming, stream formatting and collision-test progress. - Completed 12/15/2026
    - Corrected the FNV-1a function and menu names, restored decimal formatting, enforced a minimum before calculating the threshold, and continued testing after collisions.
- [ ] Convert characters to unsigned char before calling `std::tolower()` in the experiment.
- [ ] Document that the collision counter counts repeated hashes rather than all colliding pairs.

### Testing

- [ ] Consider adding automated tests for the command parser.
    - Numeric overflow
    - Missing required arguments
    - Optional arguments
    - Lists with and without whitespace
    - Invalid enum values
    - Quoted strings
    - Multiple commands in a single input buffer
    - Recovery after invalid commands
- [ ] Consider automated StringID tests for repeated registration, case sensitivity, forced collisions, invalid IDs and wraparound.
- [ ] Consider automated lifecycle tests for duplicate registration, startup failure, normal and repeated shutdown, and exception-driven cleanup.
- [ ] Consider floating-point comparison tests for small and large values, infinity and NaN.

## Active TODOs

### Console IO

- [ ] Improve `WindowsConsole::isSpecial()`.
    - Currently uses a manually defined whitelist of supported characters.
    - Need a smarter way to distinguish printable characters, control characters, and extended keyboard input.
    - Avoid needing to manually add characters every time a new console feature requires them.

- [x] **Const string trimming overloads** - Completed 12/14/2026
    - Previously the const overloads did not return the modified string.
    - Corrected the non-mutating overloads to return trimmed strings and subsequently moved the utilities into Core::String on 12/15/2026.
    - Numeric conversion now operates on the supplied text with trimming performed separately where necessary.

### StringID
- [ ] Add an equality operator (==) that takes a std::string_view.

### Development Workflow

- [ ] Get better about committing more frequently.
    - Make smaller commits when individual features or meaningful changes are completed.
    - Avoid accumulating an entire day's worth of unrelated changes into one commit.
    - Try to maintain daily checkpoints.
- [ ] Get into the habit of writing dev log entries more consistently.
    - Record important implementation decisions and things learned.
    - Don't necessarily wait until everything is finished.
- [ ] Keep the README updated as implemented systems become more established.
- [ ] Follow a bounded review workflow.
    - Initial review, follow-up review, and final verification limited to significant blockers.
    - Record nonessential improvements under AI Suggestions and update documentation after the checkpoint is complete.
    - Use completion dates as review acknowledgment.

## Timeline

1. Error messages through the console
	- Read and Write
	- Console commands
2. Rendering
	- light windows handle servicing
	- Will use hard coded shapes
3. Ticking system
	- Maybe a timer system
4. Input
	- Hook this to the Camera
5. Asset system
	- Will use a file similar to a .uproject to determine a project root and will use a configured folder name likely "assets" within that root to be the asset root for asset loading.
	- I also want to treat it as a path env var so that you can add multiple delimeter seperated paths and it will check there as well.
6. Load shapes for renderer
7. Collision boxes
8. Make a platforming "game"?
	- Have tick for moving platforms and gravity
	- Have collision
	- Have rendering and camera
9. Editor............?
N. ????????? 