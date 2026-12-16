# Developer notes and log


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

### Identified Bugs

- [x] **Service destructor** - Completed 12/15/2026
    - `Core::Service` does not currently declare a virtual destructor.
    - Derived services are owned through `std::unique_ptr<Service>`.
    - Deleting derived services through the base class without a virtual destructor results in undefined behavior.

- [x] **Math command subtraction**
    - Subtraction initializes the result to zero and subtracts every supplied value.
    - For example, `math (10,2,3) Subtraction` produces -15 rather than the conventional result of 5.
    - Consider initializing from the first value, as multiplication and division currently do.

- [x] **Math command division by zero**
    - Division currently does not validate whether a divisor is zero.
    - Consider producing an appropriate console error instead.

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
- [ ] Initialize service execution duration before the service's first execution.

### Engine Loop

- [x] Implement a controlled way to shut down the engine.
    - The main loop currently runs indefinitely.
    - A console exit command could be useful initially.
- [ ] Consider whether service intervals should eventually be based on elapsed time rather than the number of main loop iterations.
- [ ] Review CPU usage from the unrestricted main loop once additional services are introduced.

### Code Organization

- [x] Consider moving general string manipulation and numeric conversion utilities out of the logging system.
- [ ] Consider extracting repeated parser diagnostic logging into a dedicated function.
- [x] Consider separating command-specific types from the general-purpose typing header as the engine grows.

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

## Active TODOs

### Console IO

- [ ] Improve `WindowsConsole::isSpecial()`.
    - Currently uses a manually defined whitelist of supported characters.
    - Need a smarter way to distinguish printable characters, control characters, and extended keyboard input.
    - Avoid needing to manually add characters every time a new console feature requires them.

- [x] **Const string trimming overloads** - Completed 12/14/2026
    - The const overloads of `ltrim()`, `rtrim()`, and `trim()` do not return the modified string.
    - They currently have no observable effect.
    - `stringToNum()` calls one of these overloads, so its intended trimming does not occur.

### Development Workflow

- [ ] Get better about committing more frequently.
    - Make smaller commits when individual features or meaningful changes are completed.
    - Avoid accumulating an entire day's worth of unrelated changes into one commit.
    - Try to maintain daily checkpoints.
- [ ] Get into the habit of writing dev log entries more consistently.
    - Record important implementation decisions and things learned.
    - Don't necessarily wait until everything is finished.
- [ ] Keep the README updated as implemented systems become more established.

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