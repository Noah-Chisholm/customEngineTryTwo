# Closed TODOs

## Completed TODOs

### Console IO

- [x] **Const string trimming overloads** - Completed 12/14/2026
    - Previously the const overloads did not return the modified string.
    - Corrected the non-mutating overloads to return trimmed strings and subsequently moved the utilities into Core::String on 12/15/2026.
    - Numeric conversion now operates on the supplied text with trimming performed separately where necessary.

- [x] Improve `WindowsConsole::isSpecial()`. - Completed 12/23/2026
    - Replaced the manual whitelist with `std::isprint` plus carriage return/newline handling, and separated control and extended-key processing. Remaining edge cases are recorded in AI suggestions.

## Completed AI Suggestions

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

### FlagSet

- [x] Correct single-flag construction and macro configuration. - Completed 12/17/2026
    - Added an enum-value constructor and enabled the conforming MSVC preprocessor; removed duplicate pragma and accidental region text.

### Architecture and Safety

- [x] Initialize service execution duration before the service's first execution. - Completed 12/15/2026
    - Value-initialized `lastDuration`.

- [x] Prevent duplicate service identifiers. - Completed 12/15/2026
    - Rejects duplicate StringIDs, returns an uninitialized identifier and nulls the output pointer.

### Engine Loop

- [x] Implement a controlled way to shut down the engine. - Completed 12/15/2026
    - Added the static Engine class, exit command and two-phase shutdown. Services prepare to stop before final destruction after the active service pass.
    - Corrected the original use-after-free and the subsequent shutdown guard regression.

- [x] Handle failed console registration at engine startup. - Completed 12/15/2026
    - Throws a runtime exception rather than entering the loop without a successfully registered console.

### Code Organization

- [x] Consider moving general string manipulation and numeric conversion utilities out of the logging system. - Completed 12/15/2026
    - Moved these functions to dedicated Core::String files.

- [x] Consider separating command-specific types from the general-purpose typing header as the engine grows. - Completed 12/15/2026
    - Moved types and implementations to ConsoleIO::Command and aligned the source and header directories.

### StringID

- [x] Resolve collisions without terminating the engine. - Completed 12/15/2026
    - Linear probing reuses identical strings and resolves different strings to distinct IDs; zero is reserved, including during wraparound.

- [x] Prevent StringID lookup from modifying the registry. - Completed 12/15/2026
    - `getString()` uses a const non-inserting lookup and returns an empty view for missing IDs.

### Development Utilities

- [x] Exclude hashing experiments from the default build. - Completed 12/15/2026
    - Added CMake `EXCLUDE_FROM_ALL`.

- [x] Correct experiment naming, stream formatting and collision-test progress. - Completed 12/15/2026
    - Corrected the FNV-1a function and menu names, restored decimal formatting, enforced a minimum before calculating the threshold, and continued testing after collisions.

### Console IO Improvements (12/23/2026)

- [x] Add support for backspace and basic console input editing. - Completed 12/23/2026
    - Added backspace, insertion at the cursor, left/right movement and redraw tracking.

- [x] Properly consume extended keyboard input sequences from `_getch()`. - Completed 12/23/2026
    - Handles both 0 and 224 prefixes and consumes the following key code.

### Rendering and Lifecycle (12/23/2026)

- [x] Correct rendering mode enumeration offset. - Completed 12/23/2026
    - Adds one to the zero-based command option index to account for the Beg sentinel.

- [x] Apply color clamping. - Completed 12/23/2026
    - Assigns clamp results and uses validated linear color types.

- [x] Clear the entire console line during redraw. - Completed 12/23/2026
    - Uses ANSI 2K clearing and assembled redraw output.

- [x] Implement renderer cleanup and check Present HRESULT. - Completed 12/23/2026
    - Releases COM resources in the deallocation path and throws on failed presentation.

- [x] Use an sRGB render target view for linear rendering colors. - Completed 12/23/2026
    - Explicit sRGB RTV format with UNORM swap chain.

- [x] Check every startup dependency result. - Completed 12/23/2026
    - Breaks only when an unsatisfied dependency is found, rather than after the first result.
