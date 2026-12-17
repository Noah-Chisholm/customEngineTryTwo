#include "Core/engine.h"
#include "ConsoleIO/Windows/winConsole.h"
#include "ConsoleIO/logging.h"
#include "Display/Windows/winWindow.h"

#include <stdexcept>

using namespace Core;

void Engine::startEngine() {
	if (!running || shutDownRequested) return;
	ConsoleIO::Windows::WindowsConsole* console;
	if (Core::Service::registerService(console, "Console Service").isInitilized() && console) console->startService();
	else throw std::runtime_error("Failed to register console service.");

	Display::Windows::WinWindow* mainWindow;
	if (Core::Service::registerService(mainWindow, "Main Window").isInitilized() && mainWindow) mainWindow->startService();
	else throw std::runtime_error("Failed to register the main window.");

	while (running) {
		Core::Service::performServices();
		if (shutDownRequested) shutDownEngine();
	}
}

void Core::Engine::requestShutDown() {
	if (!running || shutDownRequested) return;
	shutDownRequested = true;
	Core::Service::requestShutDown();
}

void Core::Engine::shutDownEngine() {
	if (!running) return;
	ConsoleIO::log("Engine shutdown commencing...\n", ConsoleIO::ELogType::INFO);
	running = false;
	Core::Service::shutDownServices();
}