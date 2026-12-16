#pragma once

#include <vector>
#include <concepts>
#include <memory>

#include "typing.h"
#include "Core/stringID.h"
#include "timeProfiling.h"

namespace Core {
	class Service {
	protected:
		virtual void performService() = 0;
		virtual void registerCommands() = 0;
		virtual void shutDown() = 0;
		virtual void startShutDown() = 0;
	public:
		virtual ~Service() = default;

		static void performServices();
		static void shutDownServices();
		static void requestShutDown();
		
		template <typename T, typename... Args>
			requires std::derived_from<T, Service> && (!std::same_as<T, Service>)
		static StringID registerService(T*& serviceRef, std::string_view id, Args&&... args) {
			auto service = std::make_unique<T>(
				std::forward<Args>(args)...
			);

			service->id = StringID(id);
			static_cast<Service&>(*service).registerCommands();

			StringID idOut = service->id;
			serviceRef = service.get();

			services.push_back(std::move(service));

			return idOut;
		}

		static bool unregisterService(StringID serviceID);

		void startService();
		void stopService();

		StopWatch::TimeMs getLastDuration() const;
	private:
		void performService_Internal();
		static arrIdx getServiceByID(StringID id);

		static std::vector<std::unique_ptr<Service>> services;
		StringID id;

		bool running = false;
		int32 interval = -1;
		int32 curInterval = 0;
		StopWatch::TimeMs lastDuration;
	};
};