#include "Core/servicing.h"
#include "Core/timeProfiling.h"
#include "ConsoleIO/logging.h"

using namespace Core;

std::vector<std::unique_ptr<Service>> Service::services{};
std::vector<Service*> Service::toRegister{};
std::vector<Service*> Service::remainingToShutdown{};

void Core::Service::performServices() {
	registerService();
	for (arrIdx i = 0; i < services.size(); i++) {
		if (services[i]->isRunning()) services[i]->performService_Internal();
	}
}

void Core::Service::shutDownServices() {
	ConsoleIO::log("Engine services shutdown commencing...", ConsoleIO::ELogType::INFO);
	arrIdx i = -1;
	while (remainingToShutdown.size() > 0) {
		i = (i + 1) % remainingToShutdown.size();
		arrIdx counter = 0;
		bool canShutDown = true;
		std::vector<bool> foundList(remainingToShutdown[i]->shutdownDepedencies.size(), false);
		for (const StringID& dep : remainingToShutdown[i]->shutdownDepedencies) {
			for (const auto& s : services) {
				if (!s->destructed && s->id == dep) {
					foundList[counter] = true;
					canShutDown = false;
					break;
				}
			}
			counter++;
		}
		if (!canShutDown) {
			std::string depList;
			bool first = true;
			for (arrIdx c = 0; c < foundList.size(); c++) {
				if (foundList[c]) {
					if (!first) depList += ",\n";
					depList += remainingToShutdown[i]->shutdownDepedencies[c].getString();
					first = false;
				}
			}
			ConsoleIO::logFormatted("Waiting to shutdown {}!\nThe following depedencies are not yet shutdown:\n{{{}}}", ConsoleIO::ELogType::WARNING_HIGH, remainingToShutdown[i]->id.getString(), depList);
			continue;
		}
		ConsoleIO::logFormatted("Now shutting down \"{}\"...", ConsoleIO::ELogType::INFO, remainingToShutdown[i]->id.getString());
		remainingToShutdown[i]->shutDown();
		remainingToShutdown[i]->constructed = false;
		remainingToShutdown[i]->destructed = true;
		ConsoleIO::logFormatted("{} successfully shutdown!", ConsoleIO::ELogType::INFO, remainingToShutdown[i]->id.getString());
		remainingToShutdown.erase(remainingToShutdown.begin() + i);
	}
	toRegister.clear();
	remainingToShutdown.clear();
	services.clear();
	ConsoleIO::log("Engine services shutdown finished!", ConsoleIO::ELogType::INFO);
}

void Core::Service::requestShutDown() {
	for (arrIdx i = 0; i < services.size(); i++) {
		services[i]->startShutDown();
		remainingToShutdown.push_back(services[i].get());
	}
}

//bool Service::unregisterService(StringID serviceID)
//{
//	arrIdx toUnregister = getServiceByID(serviceID);
//	if (toUnregister < services.size()) {
//		services[toUnregister]->startShutDown();
//		services[toUnregister]->shutDown();
//		services.erase(services.begin() + toUnregister);
//		return true;
//	}
//	return false;
//}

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

bool Core::Service::isRunning() const
{
	return running && constructed && !destructed;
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

void Core::Service::registerService() {
	if (toRegister.size() == 0) return;
	for (arrIdx curServiceIdx = 0; curServiceIdx < toRegister.size(); curServiceIdx++) {
		const auto& curService = toRegister[curServiceIdx];
		std::vector<bool> foundList(curService->startDepedencies.size(), false);
		for (const auto& s : services) {
			for (arrIdx i = 0; i < curService->startDepedencies.size(); i++)
			{
				if (s->constructed && s->id == curService->startDepedencies[i]) {
					foundList[i] = true;
					break;
				}
			}
		}
		bool allDepsFound = true;
		for (bool v : foundList) {
			if (!v) {
				allDepsFound = false;
				break;
			}
		}

		if (allDepsFound) {
			curService->construct();
			curService->constructed = true;
			toRegister.erase(toRegister.begin() + curServiceIdx);
			ConsoleIO::logFormatted("Successfully Registered {}!", ConsoleIO::ELogType::INFO, curService->id.getString());
			break;
		}
		else {
			std::string depList;
			bool first = true;
			for (arrIdx i = 0; i < foundList.size(); i++) {
				if (!foundList[i]) {
					if (!first) depList += ",\n";
					depList += curService->startDepedencies[i].getString();
					first = false;
				}
			}
			if (++curService->registrationAttempts >= maxRegistrationAttempts) {
				ConsoleIO::logFormatted("Failed to register {}!\nMissing depedencies:\n{{{}}}", ConsoleIO::ELogType::ERROR_HIGH, curService->id.getString(), depList);
				toRegister.erase(toRegister.begin() + curServiceIdx);
			}
			else {
				ConsoleIO::logFormatted("Waiting to register {}!\nMissing depedencies:\n{{{}}}", ConsoleIO::ELogType::WARNING_HIGH, curService->id.getString(), depList);
			}
		}
	}
}