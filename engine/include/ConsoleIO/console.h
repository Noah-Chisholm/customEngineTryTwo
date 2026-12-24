#pragma once

#include <vector>

#include "Core/servicing.h"
#include "Core/typing.h"
#include "ConsoleIO/commands.h"

namespace ConsoleIO {
	class Console : public Core::Service {

	public:
		enum class ECharacterType {
			CTRL,
			PRINTABLE,
			EXTENDED,
			UNHANDLED
		};
		Console();

		static arrIdx findCommandByBase(const std::string& toSearch);

		static void registerCommand(Command::SCommand toRegister, bool replaceExisting = false);
	protected:
		void performService() override;
		void registerCommands() override;
		void shutDown() override;
		void startShutDown() override;

		virtual bool populateInputBuf() = 0;
		virtual ECharacterType isSpecial(int32 toCheck) = 0;

		std::string inputBuf;
	private:

		void handleCommand();

		static std::vector<Command::SCommand> registeredCommands;

		static int8 makeCommandArg(Command::CommandValue& toPopulate, const std::string& paramStr, const Command::SCommandParam* paramData);

		static constexpr arrIdx HELP_PAGE_MAX_ENTRIES = 10;

		enum EState {
			parseCmd,
			cmdFound,
			baseFound,
			commandNotRegistered,
			gatherParams,
			execute,
			extractParam,
			paramFound,
			reset,
			stop,
		};

		EState parserState = parseCmd;
	protected:
		arrIdx curBufPos = 0;
		bool inputBufChanged = false;
	};
};