# Developer notes and log

## 12/23/2026

### Direct3D 11 Rendering

I got the first basic rendering path working. The renderer creates the Direct3D 11 device and immediate context, gets the DXGI interfaces and creates a double-buffered swap chain for the main window. For now the only rendering mode is solidBGFillTest. I can select it with switchRendererMode and change the linear RGB background color with setSolidBGFillTestColor.

I spent some time understanding the difference between the device, context, adapter, factory, swap chain and render target view. I kept the swap chain UNORM and made the render target view explicitly sRGB so that linear colors are converted for display. I also corrected the render mode enum offset, assigned the results of std::clamp and added HRESULT checking to Present.

I separated allocation and deallocation from starting and stopping the service because I eventually want to be able to reconfigure rendering without permanently shutting down the renderer. The cleanup path clears context state, releases the target and swap chain, flushes and releases the remaining COM interfaces. Runtime reconfiguration itself is not implemented yet.

### Math Library

I originally only meant to make the RGB and RGBA linear color structures. I wanted their channels to always be between 0 and 1 while still representing their relationship to the primitive floating-point structures. That turned into a much larger inheritance and composition redesign of math.h.

I used CRTP for shared three- and four-component floating-point operations so that derived types retain their own return types. I decided to use vectors for positions too, rather than maintain a separate position type. The library now has float and double vectors, scales, Euler rotations, quaternions and transformations, with operations appropriate to each type. I used composition and validated accessors for colors, and added byte sRGB conversion, keeping alpha linear. I also worked through quaternion multiplication, normalization, rotation and interpolation, and the order of scale, rotation and translation in transformations.

### Console IO

I added basic editing, left and right cursor movement and handling of extended keyboard input. I replaced the printable-character whitelist with character classification and worked on multiline input and wrapped-line redraw. I originally tried to minimize flicker by only redrawing changed text, but constructing the complete redraw string before writing it to std::cout reduced flicker without that complexity. I restored whole-line clearing and added cursor row and column tracking.

I disabled processed console input so that Ctrl+C can be handled as a controlled engine shutdown request. The parser ignores carriage returns and resets the input buffer and cursor after processing. The multiline cursor arithmetic is still something I may revisit; I retained the adjustment that worked in my limited testing.

### Service Lifecycle

I added startup and shutdown dependencies between services. Service objects are created and queued first, and their construct hooks initialize resources once startup dependencies are satisfied. I added typed service lookup and a StringID constructor accepting const char* to make dependency lists easier to write. The renderer waits for the main window to initialize, and the main window waits for the renderer to shut down before destroying the window.

I corrected a dependency check that was only examining the first result. Startup retries are bounded, but shutdown dependencies are more difficult because simply giving up on cleanup is not a satisfactory solution. I am deferring cycle detection and a more robust shutdown strategy for now. Individual service unregistration is disabled while this lifecycle is being developed.

### Development Process and Next Steps

I got sidetracked by the math library and accumulated several days of work without keeping up with the smaller commits and dev log entries I intended to make. This is one combined entry rather than trying to reconstruct individual days. I separated the development log, active TODOs, AI suggestions and completed items to keep the working documents manageable.

Next I want to draw a triangle directly in the rendering pipeline and use console commands to change its normalized screen coordinates and individual vertex colors. Then I want to experiment with hardcoded 3D geometry and a camera, followed by event-based input for camera movement. I may need ticking for smooth time-based movement, but I have not decided when to implement it.

After the camera is moving, I want to introduce a mesh representation that can reference shared hardcoded vertex arrays and store independent transformations so that I can spawn multiple instances efficiently. This comes before the asset system. I am not planning to build a full scene component or static mesh pipeline for the initial rendering tests.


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
