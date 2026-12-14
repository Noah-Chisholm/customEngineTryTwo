#pragma once

#include "ConsoleIO/console.h"
#include "Core/typing.h"

namespace ConsoleIO {
	namespace Windows {
		class WindowsConsole : public Console {
		public:
		protected:
			virtual bool populateInputBuf() override;
			virtual ECharacterType isSpecial(int32 toCheck) override;
		};
	};
};