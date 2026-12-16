#include "ConsoleIO/Windows/winConsole.h"
#include "ConsoleIO/logging.h"

#include <conio.h>

using namespace ConsoleIO::Windows;

bool WindowsConsole::populateInputBuf()
{
	bool cmdAcquired = false;
	while (_kbhit()) {
		int32 typed = _getch();
		if (isSpecial(typed) != ECharacterType::PRINTABLE) {
			ConsoleIO::logFormatted("Found special char: {}", ELogType::WARNING_LOW, typed);
		}
		else {
			char toAppend = static_cast<char>(typed);
			if (toAppend == '\r' || toAppend == '\n') {
				if (!_kbhit()) cmdAcquired = true;
				std::cout << '\n';
				inputBuf += '\n';
			}
			else {
				inputBuf += toAppend;
				std::cout << toAppend;
			}
		}
	}
	return cmdAcquired;
}

ConsoleIO::Console::ECharacterType WindowsConsole::isSpecial(int32 toCheck)
{
	if ((toCheck < 'A' || toCheck > 'Z') && (toCheck < 'a' || toCheck > 'z') && (toCheck < '0' || toCheck > '9') && (toCheck != '\n' && toCheck != '\r' && toCheck != ' ' && toCheck != '(' && toCheck != ')' && toCheck != ',' && toCheck != '\"' && toCheck != '.' && toCheck != '-')) {
		return ECharacterType::UNHANDLED;
	}
	else {
		return ECharacterType::PRINTABLE;
	}
}