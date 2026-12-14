#include "ConsoleIO/Windows/winConsole.h"
#include "Core/servicing.h"
#include "ConsoleIO/logging.h"
int main()
{
	bool running = true;
	ConsoleIO::Windows::WindowsConsole* console;
	Core::Service::registerService(console);
	console->startService();
	while (running) {
		Core::Service::performServices();
		//ConsoleIO::log("Running", ELogType::INFO);
	}
}