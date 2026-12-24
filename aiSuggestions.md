# AI Suggestions

This section contains bugs, potential issues, and improvements identified by AI during code reviews.

These are suggestions rather than planned development tasks. Items can be moved into the Active TODOs section if I decide to address them.

Completion dates indicate that the implementation has been reviewed and acknowledged, not necessarily independently built or runtime-tested.

### Window Management

- [ ] Consider diagnostic logging for failed native cleanup calls; retries are not required for the current final shutdown design.

- [ ] Consider RAII ownership for native resources if service registration or cleanup becomes more complex.

- [ ] Copy transient message payloads before deferring them when input handling expands.

- [ ] Consider checking GWLP_USERDATA assignment failures and preserving the original native creation error code.

### FlagSet

- [ ] Document the 1–64 enumerator range and individual-bit-mask assumptions.

- [ ] Consider duplicate entries in hasExactlyOneFlagOf and tests for each underlying type boundary.

### Console IO Improvements

- [ ] Validate multiline cursor arithmetic, including Enter at the end of the buffer, wrapping, resize and redraw after logging. The current row adjustment was deliberately retained after limited user testing.

- [ ] Avoid passing negative signed char values to `std::isprint`; check console mode/width query failures and consider restoring the original input mode.

- [ ] Add support for escaped quotation marks in string parameters.

- [ ] Improve diagnostics for malformed quotations and lists.

- [ ] Implement collected parameter dumping in the command parser diagnostics.

- [ ] Consider adding command history and autocomplete at some point.

### Rendering

- [ ] Make debug-layer use configurable and improve device creation diagnostics/fallbacks where needed.

- [ ] Handle resize and display-mode changes when runtime reconfiguration is implemented; ensure rendering cannot execute with deallocated resources.

- [ ] Remove redundant color clamps where validated color types already enforce the invariant; exclude the Beg sentinel in render mode validation.

### Architecture and Safety

- [ ] Fix invalidated queue-element reference in `Service::registerService()`: `curService` is a reference to a vector element used after `toRegister.erase()`. Copy the pointer by value or log before erasing. This is a correctness issue identified during documentation source inspection.

- [ ] Add compile-time assertions to ensure that EDataType and CommandValue remain synchronized.

- [ ] Consider catching callback exceptions so that an individual command cannot unexpectedly terminate the engine.

- [ ] Review the lifetime of commands registered by services.
    - Unregistering a service may leave commands containing callbacks that reference the destroyed service.

- [ ] Review command registry modifications during command execution.
    - Adding or replacing commands from a callback could invalidate references to registered commands.

- [ ] Consider deferred service unregistration to prevent destruction of active services.

- [ ] Review registration exception safety, including partially registered callbacks and output pointers.

### Engine Loop

- [ ] Improve exception-safe shutdown as more services are introduced.
    - The entry point attempts cleanup on standard exceptions; consider exceptions from cleanup hooks, safe direct shutdown boundaries and cleanup of partially initialized services. Dependency ordering now exists, but circular shutdown dependencies can cause an infinite loop; cycle/no-progress detection is deferred.

- [ ] Consider whether service intervals should eventually be based on elapsed time rather than the number of main loop iterations.

- [ ] Review CPU usage from the unrestricted main loop once additional services are introduced.

### Code Organization

- [ ] Consider extracting repeated parser diagnostic logging into a dedicated function.

- [ ] Consider distinct names for mutating and non-mutating trim functions, since overload selection depends on constness.

- [ ] Periodically review direct standard library header dependencies.

### StringID

- [ ] Consider serialization of original strings or string tables rather than relying on order-dependent resolved IDs.

- [ ] Revisit registry memory usage and synchronization if larger systems or concurrent registration are introduced.

### Development Utilities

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

- [ ] Consider tests for color invariants, quaternion rotation and interpolation, and transformation composition. Document TRS limitations with nonuniform scale.
