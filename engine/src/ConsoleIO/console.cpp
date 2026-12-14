#include "ConsoleIO/console.h"
#include "ConsoleIO/logging.h"
#include "Core/typing.h"

#include <cctype>
#include <utility>
#include <string_view>

using namespace ConsoleIO;

std::vector<SCommand> Console::registeredCommands{};

Console::Console() {
}

arrIdx Console::findCommandByBase(const std::string& toSearch)
{
	for (arrIdx i = 0; i < registeredCommands.size(); i++) {
		if (registeredCommands[i].base == toSearch) {
			return i;
		}
	}
	return static_cast<arrIdx>(-1);
}

void Console::performService() {
	if (populateInputBuf()) handleCommand();
}

void Console::registerCommands() {
	SCommand helpCommand;
	helpCommand.base = "help";
	helpCommand.desc = "Displays the help screen.";
	SCommandParam pageNum;
	pageNum.name = "Page Number";
	pageNum.desc = "The page number to select, leave empty to get the number of valid pages.";
	pageNum.optional = true;
	pageNum.listable = false;
	pageNum.type = EDataType::UINT;
	helpCommand.params.push_back(pageNum);
	helpCommand.toCall = COMMAND_CALLBACK_SIGNATURE {
		uint32 pageNum = 0;
		arrIdx maxPages = (registeredCommands.size() + HELP_PAGE_MAX_ENTRIES - 1) / HELP_PAGE_MAX_ENTRIES;
		for (const SCommandArgument& arg : params) {
			if (arg.name == "Page Number") pageNum = unpackCommandArgument<EDataType::UINT>(arg);
		}
		pageNum = std::min((arrIdx)pageNum, maxPages);
		if (pageNum > 0) {
			arrIdx start = (pageNum - 1) * HELP_PAGE_MAX_ENTRIES;
			arrIdx end = std::min(start + HELP_PAGE_MAX_ENTRIES, registeredCommands.size());
			bool first = true;
			std::string toPrint = "";
			for (arrIdx i = start; i < end; i++) {
				if (!first) toPrint += "\n\n";
				toPrint += registeredCommands[i].helpString();
				first = false;
			}
			ConsoleIO::log(toPrint, ELogType::INFO);
		}
		else {
			ConsoleIO::logFormatted("Maximum Pages: {}\n{}", ELogType::INFO, maxPages, myCmd->helpString());
		}
		};
	registerCommand(helpCommand);

	SCommand exampleMathCommand;
	exampleMathCommand.base = "math";
	//exampleMathCommand.desc = "This is a command to test the command parser." // Uncomment to make the warning about the missing desc go away.
	SCommandParam valueList;
	valueList.name = "Values";
	valueList.desc = "The values to operate on.";
	valueList.optional = false;
	valueList.listable = true;
	valueList.type = EDataType::FLOAT;
	exampleMathCommand.params.push_back(valueList);
	SCommandParam operation;
	operation.name = "Operation";
	operation.desc = "The operation to perform, default = Addition";
	operation.optional = true;
	operation.type = EDataType::ENUM;
	static constexpr std::string_view operationOptions[] = {
		"Addition",
		"Multiplication",
		"Subtraction",
		"Division"
	};

	operation.enumOptions = operationOptions; //Uncomment to stop the error about missing enumOptions
	exampleMathCommand.params.push_back(operation);
	exampleMathCommand.toCall = COMMAND_CALLBACK_SIGNATURE{
		std::vector<float> values;
		enum class EOperation : arrIdx {
			add,
			mult,
			sub,
			div
		};
		EOperation operation = EOperation::add;
		for (const SCommandArgument& arg : params) {
			if (arg.name == "Values") values = unpackCommandArgumentList<EDataType::FLOAT>(arg);
			else if (arg.name == "Operation") operation = static_cast<EOperation>(unpackCommandArgument<EDataType::ENUM>(arg));
		}
		float result = 0.0f;
		switch (operation)
		{
		case EOperation::add:
			for (const float& f : values) {
				result += f;
			}
			break;
		case EOperation::mult: {
			bool first = true;
			for (const float& f : values) {
				if (first) {
					result = f;
					first = false;
				}
				else {
					result *= f;
				}
			}
			break;
		}
		case EOperation::sub: {
			for (const float& f : values) {
				result -= f;
			}
			break;
		}
		case EOperation::div: {
			bool first = true;
			for (const float& f : values) {
				if (first) {
					result = f;
					first = false;
				}
				else {
					result /= f;
				}
			}
			break;
		}
		default:
			break;
		}
		ConsoleIO::logFormatted("Result = {}", ELogType::INFO, result);
	};
	registerCommand(exampleMathCommand);
}

void Console::handleCommand() {
	if (inputBuf.empty()) return;
	std::string curCommand = "";
	std::string curBase = "";
	std::string curParamStr = "";
	arrIdx inputBufPos = 0;
	arrIdx curCommandPos = 0;
	arrIdx curParamIdx = 0;
	const SCommand* toExecute = nullptr;
	const SCommandParam* curParam = nullptr;
	std::vector<SCommandArgument> params;
	bool insideString = false;
	bool insideList = false;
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
	EState state = parseCmd;
	while (state != stop) {
		switch (state)
		{
		case parseCmd: { // parse a command until \\n
			if (inputBufPos < inputBuf.size()) {
				char read = inputBuf[inputBufPos++];
				if (read == '\n') {
					trim(curCommand);
					if (curCommand.empty()) state = reset;
					else state = cmdFound;
				}
				else {
					curCommand += read;
				}
			}
			else {
				trim(curCommand);
				if (curCommand.empty()) {
					state = stop;
				}
				else {
					state = cmdFound;
				}
			}
			break;
		}
		case cmdFound: { // parse command base
			if (curCommandPos < curCommand.size()) {
				char read = curCommand[curCommandPos++];
				if (std::isspace(static_cast<unsigned char>(read))) {
					state = baseFound;
				}
				else {
					curBase += read;
				}
			}
			else {
				state = baseFound;
			}
			break;
		}
		case baseFound: {
			state = commandNotRegistered;

			for (const SCommand& cmdTemplate : registeredCommands) {
				if (cmdTemplate.base == curBase) {
					toExecute = &cmdTemplate;
					state = gatherParams;
					break;
				}
			}
			break;
		}
		case gatherParams: {
			if (toExecute->params.size() == 0) {
				state = execute;
			}
			else {
				if (curParamIdx < toExecute->params.size()) {
					curParam = &toExecute->params[curParamIdx++];
					curParamStr = "";
					insideString = false;
					insideList = false;
					// Skip separators without changing the indexed command string.
					while (curCommandPos < curCommand.size() &&
						std::isspace(static_cast<unsigned char>(curCommand[curCommandPos]))) {
						++curCommandPos;
					}
					state = extractParam;
				}
				else {
					state = execute;
				}
			}
			break;
		}
		case extractParam: {
			if (curCommandPos < curCommand.size()) {
				char read = curCommand[curCommandPos++];
				if (std::isspace(static_cast<unsigned char>(read)) && !insideString && !insideList) {
					state = paramFound;
				}
				else {
					if (read == '"') insideString = !insideString;
					if (!insideString) {
						if (read == '(') insideList = true;
						else if (read == ')') insideList = false;
					}
					curParamStr += read;
				}
			}
			else {
				if (curParamStr.empty()) {
					if (curParam->optional) {
						state = execute;
					}
					else {
						ConsoleIO::logFormatted("Not enough params to execute: {}", ELogType::ERROR_LOW, toExecute->usageString());
						state = reset;
					}
				}
				else {
					state = paramFound;
				}
			}
			break;
		}
		case paramFound: {
			CommandArgument toAdd;
			if (curParam->listable) {
				if (curParamStr.size() < 2 || curParamStr[0] != '(' || !curParamStr.ends_with(')')) {
					ConsoleIO::logFormatted("{} expected a list: {}", ELogType::ERROR_LOW, curParam->name, curParam->usage());
					state = reset;
				}
				else {
					std::vector<CommandValue> listValues;
					CommandValue listValue;
					std::string curValue = "";
					arrIdx curParamStrPos = 1;
					bool insideListString = false;
					bool listClosed = false;
					while (curParamStrPos < curParamStr.size()) {
						char curChar = curParamStr[curParamStrPos++];
						if (curChar == ')' && !insideListString) {
							listClosed = true;
							break;
						}
						if (curChar == ',' && !insideListString) {
							trim(curValue);
							int8 result = makeCommandArg(listValue, curValue, curParam);
							if (result <= 0) {
								if (result == -1) {
									ConsoleIO::logFormatted("Internal command parsing error, unhandled command parameter data type. Command parser dump: {{\n\tstate: {},\n\tinputBuf: {},\n\tcurCommand: {},\n\tcurBase: {},\n\tinputBufPos: {},\n\tcurCommandPos: {}\n\ttoExecute: {},\n\tcollectedParams: Not implemented\n}}", ELogType::ERROR_MEDIUM, static_cast<int>(state), inputBuf, curCommand, curBase, inputBufPos, curCommandPos, !toExecute ? "NULL" : toExecute->dump());
								}
								state = reset;
								break;
							}
							listValues.push_back(listValue);
							curValue = "";
						}
						else {
							if (curChar == '"') insideListString = !insideListString;
							curValue += curChar;
						}
					}
					if (state == reset) break;
					if (!listClosed || curParamStrPos != curParamStr.size()) {
						ConsoleIO::logFormatted("{} expected a complete list: {}", ELogType::ERROR_LOW, curParam->name, curParam->usage());
						state = reset;
						break;
					}
					trim(curValue);
					int8 result = makeCommandArg(listValue, curValue, curParam);
					if (result <= 0) {
						if (result == -1) {
							ConsoleIO::logFormatted("Internal command parsing error, unhandled command parameter data type. Command parser dump: {{\n\tstate: {},\n\tinputBuf: {},\n\tcurCommand: {},\n\tcurBase: {},\n\tinputBufPos: {},\n\tcurCommandPos: {}\n\ttoExecute: {},\n\tcollectedParams: Not implemented\n}}", ELogType::ERROR_MEDIUM, static_cast<int>(state), inputBuf, curCommand, curBase, inputBufPos, curCommandPos, !toExecute ? "NULL" : toExecute->dump());
						}
						state = reset;
					}
					else {
						listValues.push_back(listValue);
						toAdd = std::move(listValues);
						curValue = "";
					}
				}
			}
			else {
				CommandValue valueToAdd;
				int8 result = makeCommandArg(valueToAdd, curParamStr, curParam);
				if (result <= 0) {
					if (result == -1) {
						ConsoleIO::logFormatted("Internal command parsing error, unhandled command parameter data type. Command parser dump: {{\n\tstate: {},\n\tinputBuf: {},\n\tcurCommand: {},\n\tcurBase: {},\n\tinputBufPos: {},\n\tcurCommandPos: {}\n\ttoExecute: {},\n\tcollectedParams: Not implemented\n}}", ELogType::ERROR_MEDIUM, static_cast<int>(state), inputBuf, curCommand, curBase, inputBufPos, curCommandPos, !toExecute ? "NULL" : toExecute->dump());
					}
					state = reset;
				}
				toAdd = valueToAdd;
			}
			if (state == reset) break;
			SCommandArgument wrappedToAdd;
			wrappedToAdd.data = std::move(toAdd);
			wrappedToAdd.name = curParam->name;
			params.push_back(std::move(wrappedToAdd));
			state = gatherParams;
			break;
		}
		case execute: {
			toExecute->toCall(std::span<const SCommandArgument>(params), toExecute);
			state = reset;
			break;
		}
		case commandNotRegistered: {
			ConsoleIO::logFormatted("Could not find command \"{}\"", ELogType::WARNING_LOW, curBase);
			state = reset;
			break;
		}
		case reset: {
			curCommand = "";
			curBase = "";
			curParamStr = "";
			curCommandPos = 0;
			curParamIdx = 0;
			toExecute = nullptr;
			curParam = nullptr;
			params.clear();
			insideString = false;
			insideList = false;
			state = parseCmd;
			break;
		}
		default:
			ConsoleIO::logFormatted("Internal command parsing error, unhandled state machine state. Command parser dump: {{\n\tstate: {},\n\tinputBuf: {},\n\tcurCommand: {},\n\tcurBase: {},\n\tinputBufPos: {},\n\tcurCommandPos: {}\n\ttoExecute: {},\n\tcollectedParams: Not implemented\n}}", ELogType::ERROR_MEDIUM, static_cast<int>(state), inputBuf, curCommand, curBase, inputBufPos, curCommandPos, !toExecute ? "NULL" : toExecute->dump());
			state = reset;
		}
	}
	inputBuf = "";
}

void Console::registerCommand(SCommand toRegister, bool replaceExisting) {
	ConsoleIO::trim(toRegister.base);
	ConsoleIO::trim(toRegister.desc);
	if (toRegister.base.empty()) {
		ConsoleIO::log("Cannot register a command when the base is empty! Registered commands unchanged.", ELogType::ERROR_LOW);
		return;
	}
	for (const char& c : toRegister.base) {
		if (std::isspace(static_cast<unsigned char>(c))) {
			ConsoleIO::log("Cannot register a command when the base contains white space! Registered commands unchanged.", ELogType::ERROR_LOW);
			return;
		}
	}
	if (!toRegister.toCall) {
		ConsoleIO::log("Cannot register a command without a valid call back, toCall cannot be null. Registered commands unchanged.", ELogType::ERROR_HIGH);
		return;
	}

	bool seenOptional = false;
	for (const SCommandParam& p : toRegister.params) {
		if (p.type == EDataType::UNINITILIZED) {
			ConsoleIO::log("Parameter type was UNINITILIZED, parameters must have a type. Registered commands unchanged.", ELogType::ERROR_HIGH);
			return;
		}
		if (p.optional) {
			seenOptional = true;
		}
		else {
			if (seenOptional) {
				ConsoleIO::log("All optional params must be at the end. Registered commands unchanged.", ELogType::ERROR_LOW);
				return;
			}
		}
		if (p.type == EDataType::ENUM && p.enumOptions.size() == 0) {
			ConsoleIO::log("Parameters of type ENUM must have at least one enum option. Registered commands unchanged.", ELogType::ERROR_LOW);
			return;
		}
	}

	if (toRegister.desc.empty()) {
		ConsoleIO::log("Bad practice to leave the command description empty. Recommened to fix.", ELogType::WARNING_LOW);
	}

	arrIdx existingCmd = findCommandByBase(toRegister.base);
	if (existingCmd == static_cast<arrIdx>(-1)) {
		registeredCommands.push_back(std::move(toRegister));
	}
	else {
		if (replaceExisting) {
			ConsoleIO::logFormatted("Replaced existing command of \"{}\"!\nOld command dump:{}\nNew command dump: {}", ELogType::WARNING_LOW, toRegister.base, registeredCommands[existingCmd].dump(), toRegister.dump());
			registeredCommands[existingCmd] = std::move(toRegister);
		}
		else {
			ConsoleIO::logFormatted("Attempted to register command of base \"{}\" which already exists, no command registered!", ELogType::WARNING_HIGH, toRegister.base);
		}
	}
}

int8 ConsoleIO::Console::makeCommandArg(CommandValue& toPopulate, const std::string& paramStr, const SCommandParam* paramData) {
	switch (paramData->type)
	{
	case EDataType::FLOAT: {
		float toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected a float got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::FLOAT)>(toParse);
		return true;
	}
	case EDataType::DOUBLE: {
		double toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected a double got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::DOUBLE)>(toParse);
		return true;
	}
	case EDataType::BYTE: {
		int8 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected a byte got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::BYTE)>(toParse);
		return true;
	}
	case EDataType::UBYTE: {
		uint8 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected an unsigned byte got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::UBYTE)>(toParse);
		return true;
	}
	case EDataType::HALFWORD: {
		int16 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected a short got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::HALFWORD)>(toParse);
		return true;
	}
	case EDataType::UHALFWORD: {
		uint16 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected an unsigned short got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::UHALFWORD)>(toParse);
		return true;
	}
	case EDataType::INT: {
		int32 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected an int got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::INT)>(toParse);
		return true;
	}
	case EDataType::UINT: {
		uint32 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected an unsigned int got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::UINT)>(toParse);
		return true;
	}
	case EDataType::LONG: {
		int64 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected a long got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::LONG)>(toParse);
		return true;
	}
	case EDataType::ULONG: {
		uint64 toParse = 0;
		if (!ConsoleIO::stringToNum(paramStr, toParse)) {
			ConsoleIO::logFormatted("{} expected an unsigned long got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		toPopulate.emplace<static_cast<arrIdx>(EDataType::ULONG)>(toParse);
		return true;
	}
	case EDataType::ENUM: {
		for (arrIdx i = 0; i < paramData->enumOptions.size(); i++) {
			const std::string_view option = paramData->enumOptions[i];
			if (option == paramStr) {
				// Enum values are zero-based indices stored as uint64.
				toPopulate.emplace<static_cast<arrIdx>(EDataType::ENUM)>(i);
				return true;
			}
		}
		ConsoleIO::logFormatted("{} expected an enum in Values: {{{}}} and got {}", ELogType::ERROR_LOW, paramData->name, paramData->enumValues(), paramStr);
		return false;
	}
	case EDataType::STRING: {
		if (paramStr.size() < 2 || paramStr[0] != '\"' || !paramStr.ends_with('\"')) {
			ConsoleIO::logFormatted("{} expected a quoted string got {}", ELogType::ERROR_LOW, paramData->name, paramStr);
			return false;
		}
		else {
			toPopulate.emplace<static_cast<arrIdx>(EDataType::STRING)>(paramStr.substr(1, paramStr.size() - 2));
		}
		return true;
	}
	default:
		return -1;
	}
}
