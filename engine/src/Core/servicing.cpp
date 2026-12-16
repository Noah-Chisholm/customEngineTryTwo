#include "Core/servicing.h"
#include "Core/timeProfiling.h"
#include "ConsoleIO/logging.h"

using namespace Core;

std::vector<std::unique_ptr<Service>> Service::services{};

void Core::Service::performServices() {
	for (arrIdx i = 0; i < services.size(); i++) {
		if (services[i]->running) services[i]->performService_Internal();
	}
}

void Core::Service::shutDownServices() {
	ConsoleIO::log("Engine services shutdown commencing...", ConsoleIO::ELogType::INFO);
	for (arrIdx i = 0; i < services.size(); i++) {
		ConsoleIO::logFormatted("Now shutting down \"{}\"...", ConsoleIO::ELogType::INFO, services[i]->id.getString());
		services[i]->shutDown();
		ConsoleIO::logFormatted("{} successfully shutdown!", ConsoleIO::ELogType::INFO, services[i]->id.getString());
	}
	services.clear();
	ConsoleIO::log("Engine services shutdown finished!", ConsoleIO::ELogType::INFO);
}

void Core::Service::requestShutDown() {
	for (arrIdx i = 0; i < services.size(); i++) {
		services[i]->startShutDown();
	}
}

bool Service::unregisterService(StringID serviceID)
{
	arrIdx toUnregister = getServiceByID(serviceID);
	if (toUnregister >= 0 && toUnregister < services.size()) {
		services.erase(services.begin() + toUnregister);
		return true;
	}
	return false;
}

void Service::startService() {
	running = true;
	curInterval = 0;
}

void Service::stopService() {
	running = false;
}

StopWatch::TimeMs Core::Service::getLastDuration() const
{
	return lastDuration;
}

void Service::performService_Internal() {
	if (curInterval < interval) {
		curInterval++;
	}
	else {
		curInterval = 0;
		StopWatch timer;
		performService();
		lastDuration = timer.getElapsed();
		//ConsoleIO::logFormatted("Performed a service in {} ms.", ELogType::INFO, lastDuration);
	}
}

arrIdx Service::getServiceByID(StringID id)
{
	for (arrIdx i = 0; i < services.size(); i++) {
		const Service* service = services[i].get();
		if (service && service->id == id) {
			return i;
		}
	}
	ConsoleIO::logFormatted("Could not get service by ID: \"{}\"", ConsoleIO::ELogType::ERROR_CRITICAL, id.getString());
	return -1;
}
