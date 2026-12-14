#pragma once

#include <vector>

#include "Core/servicing.h"
#include "Core/typing.h"

namespace ConsoleIO {
	class Console : public Core::Service {
	public:
		Console();

		static arrIdx findCommandByBase(const std::string& toSearch);
	protected:
		void performService() override;
		void registerCommands() override;

		virtual bool populateInputBuf() = 0;
		virtual ECharacterType isSpecial(int32 toCheck) = 0;

		std::string inputBuf;
	private:

		void handleCommand();

		static std::vector<SCommand> registeredCommands;

		static void registerCommand(SCommand toRegister, bool replaceExisting = false);

		static int8 makeCommandArg(CommandValue& toPopulate, const std::string& paramStr, const SCommandParam* paramData);

		static constexpr arrIdx HELP_PAGE_MAX_ENTRIES = 10;
	};
};