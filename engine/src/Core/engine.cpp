#include "Core/engine.h"
#include "ConsoleIO/Windows/winConsole.h"
#include "ConsoleIO/logging.h"

#include <stdexcept>

using namespace Core;

void Engine::startEngine() {
	if (!running || shutDownRequested) return;
	ConsoleIO::Windows::WindowsConsole* console;
	if (Core::Service::registerService(console, "Console Service").isInitilized() && console) console->startService();
	else throw std::runtime_error("Failed to register console service.");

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