#pragma once

#include <string>

#include "Core/servicing.h"

namespace Display {
	class Window : public Core::Service {
	public:
		Window();
	protected:
		void performService() override;
		void registerCommands() override;
		//void shutDown() override;
		//void startShutDown() override;

		virtual void createWindow();
		virtual void showWindow() = 0;
		virtual void handleEvents() = 0;
		virtual void minimizeWindow() = 0;

		static inline const std::string applicationName = "customEngineTryTwo Default Window";
	private:
	};
}