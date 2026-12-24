# Active TODOs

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
	- Will use hard coded shapes directly in the rendering pipeline
	- Draw a triangle with editable normalized screen coordinates and individual vertex colors
	- Hardcoded 3D geometry and a camera
3. Ticking system
	- Maybe a timer system
	- May defer until continuous time-based movement is needed
4. Input
	- Event-based input
	- Hook this to the Camera
5. Mesh representation and instancing
	- Reference shared hardcoded vertex arrays and store independent transformations
	- Spawn multiple instances without duplicating geometry
6. Asset system
	- Will use a file similar to a .uproject to determine a project root and will use a configured folder name likely "assets" within that root to be the asset root for asset loading.
	- I also want to treat it as a path env var so that you can add multiple delimeter seperated paths and it will check there as well.
7. Load shapes for renderer
8. Collision boxes
9. Make a platforming "game"?
	- Have tick for moving platforms and gravity
	- Have collision
	- Have rendering and camera
10. Editor............?
N. ?????????
