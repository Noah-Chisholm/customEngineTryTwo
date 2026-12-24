#include "Core/engine.h"
#include "ConsoleIO/Windows/winConsole.h"
#include "ConsoleIO/logging.h"
#include "Display/Windows/winWindow.h"
#include "Display/Rendering/Windows/Direct3D11.h"

#include <stdexcept>

using namespace Core;

void Engine::startEngine() {
	if (!running || shutDownRequested) return;
	ConsoleIO::Windows::WindowsConsole* console;
	if (Core::Service::queueRegisterService(console, "Console Service").isInitilized() && console) console->startService();
	else throw std::runtime_error("Failed to register console service.");

	Display::Windows::WinWindow* mainWindow;
	if (Core::Service::queueRegisterService(mainWindow, "Main Window", {}, { "Renderer" }).isInitilized() && mainWindow) mainWindow->startService();
	else throw std::runtime_error("Failed to register the main window.");

	Display::Rendering::Windows::Direct3D11Renderer* renderer;
	if (Core::Service::queueRegisterService(renderer, "Renderer", { "Main Window" }).isInitilized() && renderer) renderer->startService();
	else throw std::runtime_error("Failed to register the Renderer as a Direct3D11Renderer.");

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