#pragma once

#include <vector>
#include <concepts>
#include <memory>
#include <span>

#include "typing.h"
#include "Core/stringID.h"
#include "ConsoleIO/logging.h"
#include "timeProfiling.h"

namespace Core {
	class Service {
	protected:
		virtual void performService() = 0;
		virtual void registerCommands() = 0;
		virtual void shutDown() = 0;
		virtual void startShutDown() = 0;
		virtual void construct() = 0;
	public:
		virtual ~Service() = default;

		static void performServices();
		static void shutDownServices();
		static void requestShutDown();

		template<typename T>
		static T* getServiceByID(const StringID& toSearch) {
			for (const auto& s : services) {
				if (s->id == toSearch)
					return dynamic_cast<T*>(s.get());
			}

			return nullptr;
		}
		
		template <typename T>
			requires std::derived_from<T, Service> && (!std::same_as<T, Service>)
		static StringID queueRegisterService(T*& serviceRef, std::string_view id, std::initializer_list<Core::StringID> loadAfter = {}, std::initializer_list<Core::StringID> shutdownAfter = {}) {
			StringID idOut = StringID(id);

			for (const auto& s : services) {
				if (s->id == idOut) { 
					ConsoleIO::logFormatted("There is already a service with id \"{}\"", ConsoleIO::ELogType::ERROR_HIGH, s->id.getString());

					serviceRef = nullptr;
					return StringID();
				}
			}

			std::unique_ptr<Service> service = std::make_unique<T>();

			service->id = idOut;
			service->startDepedencies = std::vector(loadAfter);
			service->shutdownDepedencies = std::vector(shutdownAfter);
			static_cast<Service&>(*service).registerCommands();

			serviceRef = static_cast<T*>(service.get());

			toRegister.push_back(serviceRef);
			services.push_back(std::move(service));

			return idOut;
		}

		//static bool unregisterService(StringID serviceID);

		void startService();
		void stopService();

		StopWatch::TimeMs getLastDuration() const;

		bool isRunning() const;
	private:
		void performService_Internal();
		static arrIdx getServiceByID(StringID id);

		static std::vector<std::unique_ptr<Service>> services;
		static std::vector<Service*> toRegister;
		static std::vector<Service*> remainingToShutdown;
		static const uint32 maxRegistrationAttempts = 1000;
		StringID id;

		bool constructed = false;
		bool running = false;
		bool destructed = false;
		int32 interval = -1;
		int32 curInterval = 0;
		uint32 registrationAttempts = 0;
		StopWatch::TimeMs lastDuration{};

		std::vector<StringID> startDepedencies;
		std::vector<StringID> shutdownDepedencies;

		static void registerService();
	};
};