#include "Core/engine.h"
#include "ConsoleIO/logging.h"

#include <exception>
#include <cstdlib>

int main()
{
    try {
        Core::Engine::startEngine();
        ConsoleIO::log("Engine successfully shutdown!\n", ConsoleIO::ELogType::INFO);

        return EXIT_SUCCESS;
    }
    catch (const std::exception& e) {
        ConsoleIO::log(e.what(), ConsoleIO::ELogType::ERROR_CRITICAL);
        Core::Engine::requestShutDown();
        Core::Engine::shutDownEngine();
        return EXIT_FAILURE;
    }
}