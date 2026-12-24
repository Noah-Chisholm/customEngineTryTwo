# Active TODOs

### Console IO

- [ ] Improve `WindowsConsole::isSpecial()`.
    - Currently uses a manually defined whitelist of supported characters.
    - Need a smarter way to distinguish printable characters, control characters, and extended keyboard input.
    - Avoid needing to manually add characters every time a new console feature requires them.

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
