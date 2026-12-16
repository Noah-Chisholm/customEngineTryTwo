#pragma once

#include "Core/servicing.h"

namespace Core {
	class Engine {
	public:
		static void startEngine();

		static void requestShutDown();

		static void shutDownEngine();
	private:
		inline static bool running = true;
		inline static bool shutDownRequested = false;
		Engine() = delete;
		~Engine() = delete;
	};
}