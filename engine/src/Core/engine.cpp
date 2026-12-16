#include "Core/engine.h"
#include "ConsoleIO/Windows/winConsole.h"
#include "ConsoleIO/logging.h"

using namespace Core;

void Engine::startEngine() {
	ConsoleIO::Windows::WindowsConsole* console;
	Core::Service::registerService(console, "Console Service");
	console->startService();
	while (running) {
		Core::Service::performServices();
		//ConsoleIO::log("Running", ELogType::INFO);
		if (shutDownRequested) shutDownEngine();
	}
}

void Core::Engine::requestShutDown() {
	shutDownRequested = true;
	Core::Service::requestShutDown();
}

void Core::Engine::shutDownEngine() {
	ConsoleIO::log("Engine shutdown commencing...\n", ConsoleIO::ELogType::INFO);
	running = false;
	Core::Service::shutDownServices();
}
