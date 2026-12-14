# Developer notes and log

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