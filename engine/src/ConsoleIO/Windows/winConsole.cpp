#include "ConsoleIO/Windows/winConsole.h"
#include "ConsoleIO/logging.h"
#include "Core/engine.h"

#include <conio.h>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <algorithm>

using namespace ConsoleIO::Windows;

ConsoleIO::Windows::WindowsConsole::WindowsConsole() {

}

bool WindowsConsole::populateInputBuf()
{
	bool cmdAcquired = false;
	inputBufChanged = false;
	while (_kbhit()) {
		int32 typed = _getch();
		if (isSpecial(typed) != ECharacterType::PRINTABLE) {
			switch (typed)
			{
			case 8: {
				if (curBufPos == 0) break;
				inputBuf.erase(--curBufPos, 1);
				std::cout << "\x1b[1D \x1b[1D";
				inputBufChanged = true;
				break;
			}
			case 3: {
				Core::Engine::requestShutDown();
				break;
			}
			case 224:
			case 0: {
				int32 subTyped = _getch();
				switch (subTyped)
				{
				case 75: // left arrow
					if (curBufPos != 0) --curBufPos;
					inputBufChanged = true;
					break;
					/* uncomment if / when you create a command history
				case 72: // up arrow
					std::cout << "\x1b[1A";
					break;
					*/
				case 77: // right arrow
					if (curBufPos != inputBuf.size()) curBufPos++;
					inputBufChanged = true;
					break;
					/* uncomment if / when you create a command history
				case 80: // down arrow
					std::cout << "\x1b[1B";
					break;
					*/
				default:
					ConsoleIO::logFormatted("Unhandled special char type {}: {}", ELogType::WARNING_LOW, subTyped, typed);
					inputBufChanged = true;
					break;
				}
				break;
			}
			default:
				ConsoleIO::logFormatted("Found special char: {}", ELogType::WARNING_LOW, typed);
				inputBufChanged = true;
				break;
			}
		}
		else {
			char toAppend = static_cast<char>(typed);
			if (toAppend == '\r' || toAppend == '\n') {
				if (!_kbhit()) cmdAcquired = true;
				if (curBufPos == inputBuf.size() - 1) curBufPos++;
				inputBuf += '\n';
				inputBufChanged = true;
			}
			else {
				inputBuf.insert(inputBuf.begin() + curBufPos++, toAppend);
				inputBufChanged = true;
			}
		}
	}
	if (inputBufChanged) {
		// return to begining
		std::string toPrint = "";
		if (lastCursorRow != 0) toPrint += std::format("\x1b[{}A", lastCursorRow);
		toPrint += '\r';

		// clear all previous lines
		for (arrIdx i = 0; i < lastPrintedLines; i++) toPrint += "\x1b[2K\x1b[1B";
		toPrint += "\x1b[2K";

		// return again
		if (lastPrintedLines != 0) toPrint += std::format("\x1b[{}A", lastPrintedLines);
		toPrint += '\r';

		// print the buf
		toPrint += inputBuf;
		toPrint += '\r';

		// move to cursor position
		uint32 numNewLines = 0;
		uint32 numPrintables = 0;
		uint32 curPosCounter = 0;
		lastCursorRow = 0;
		lastCursorCol = 0;
		for (char c : inputBuf) {
			curPosCounter++;
			if (isSpecial(c) == ECharacterType::PRINTABLE) {
				if (c == '\n') {
					numNewLines++;
					numPrintables = 0;
				} else if (++numPrintables > getConsoleWidth()) {
					numNewLines++;
					numPrintables = 1;
				}
			}
			if (curPosCounter == curBufPos) {
				lastCursorCol = numPrintables;
				lastCursorRow = numNewLines;
			}
		}
		uint32 rowsUp = numNewLines - lastCursorRow;
		if (rowsUp > 0) rowsUp--;

		if (rowsUp != 0) toPrint += std::format("\x1b[{}A", rowsUp);

		if (lastCursorCol != 0) toPrint += std::format("\x1b[{}C", lastCursorCol);
		lastPrintedLines = numNewLines;
		std::cout << toPrint;
	}
	return cmdAcquired;
}

ConsoleIO::Console::ECharacterType WindowsConsole::isSpecial(int32 toCheck)
{
	if (std::isprint(toCheck) || toCheck == '\r' || toCheck == '\n') {
		return ECharacterType::PRINTABLE;
	}
	else {
		return toCheck == 0 ? ECharacterType::UNHANDLED : ECharacterType::CTRL;
	}
}

void ConsoleIO::Windows::WindowsConsole::construct() {
	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode = 0;
	GetConsoleMode(hStdin, &mode);

	SetConsoleMode(hStdin, mode & ~ENABLE_PROCESSED_INPUT);
}

int32 WindowsConsole::getConsoleWidth() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	static HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

	if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
		// srWindow coordinates are inclusive, so add 1
		return csbi.srWindow.Right - csbi.srWindow.Left + 1;
	}
	return -1; // Return -1 if stdout is redirected or an error occurs
}