#pragma once

#include "Core/servicing.h"

namespace Core {
	class Engine {
	public:
		static void startEngine();

		static void requestShutDown();
	private:
		static void shutDownEngine();
		inline static bool running = true;
		inline static bool shutDownRequested = false;
		Engine();
		~Engine();
	};
}