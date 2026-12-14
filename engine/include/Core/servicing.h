#pragma once

#include <vector>
#include <concepts>
#include <memory>

#include "typing.h"

class StopWatch;

namespace Core {
	class Service {
	protected:
		virtual void performService() = 0;
		virtual void registerCommands() = 0;
	public:
		static void performServices();
		
		template <typename T, typename... Args>
			requires std::derived_from<T, Service> && (!std::same_as<T, Service>)
		static ServiceID registerService(T*& serviceRef, Args&&... args) {
			auto service = std::make_unique<T>(
				std::forward<Args>(args)...
			);

			service->id = idCounter++;
			static_cast<Service&>(*service).registerCommands();

			ServiceID id = service->id;
			serviceRef = service.get();

			services.push_back(std::move(service));

			return id;
		}

		static bool unregisterService(ServiceID serviceID);

		void startService();
		void stopService();

		TimeMs getLastDuration() const;
	private:
		void performService_Internal();
		static arrIdx getServiceByID(ServiceID id);

		static std::vector<std::unique_ptr<Service>> services;
		static ServiceID idCounter;
		ServiceID id = -1;

		bool running = false;
		int32 interval = -1;
		int32 curInterval = 0;
		TimeMs lastDuration;
	};
};