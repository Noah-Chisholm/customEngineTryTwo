#pragma once

#include "ConsoleIO/console.h"
#include "Core/typing.h"

namespace ConsoleIO {
	namespace Windows {
		class WindowsConsole : public Console {
		public:
			WindowsConsole();
		protected:
			virtual bool populateInputBuf() override;
			virtual ECharacterType isSpecial(int32 toCheck) override;
			virtual void construct();
		private:
			int32 getConsoleWidth();
			uint32 lastPrintedLines = 0;
			uint32 lastCursorRow = 0;
			uint32 lastCursorCol = 0;
		};
	};
};