#include "ConsoleIO/logging.h"

using namespace ConsoleIO;

void ConsoleIO::printLn(std::string toPrint) {
	log(toPrint + '\n', ELogType::INFO);
}

void ConsoleIO::print(std::string toPrint) {
	log(toPrint, ELogType::INFO);
}

void ConsoleIO::log(std::string toPrint, ELogType type) {
	switch (type)
	{
	case ELogType::INFO:
		std::cout << std::format("[{}] [INFO] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::WARNING_LOW:
		std::cout << std::format("[{}] [WARNING_LOW] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::WARNING_MEDIUM:
		std::cout << std::format("[{}] [WARNING_MEDIUM] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::WARNING_HIGH:
		std::cout << std::format("[{}] [WARNING_HIGH] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::ERROR_LOW:
		std::cout << std::format("[{}] [ERROR_LOW] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::ERROR_MEDIUM:
		std::cout << std::format("[{}] [ERROR_MEDIUM] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::ERROR_HIGH:
		std::cout << std::format("[{}] [ERROR_HIGH] {}\n", get_log_timestamp(), toPrint);
		break;
	case ELogType::ERROR_CRITICAL:
		std::cout << std::format("[{}] [ERROR_CRITICAL] {}\n", get_log_timestamp(), toPrint);
		break;
	default:
		break;
	}
}

void ConsoleIO::ltrim(std::string& str) {
	str.erase(0, str.find_first_not_of(" \t\n\r\f\v"));
}

void ConsoleIO::rtrim(std::string& str) {
	str.erase(str.find_last_not_of(" \t\n\r\f\v") + 1);
}

void ConsoleIO::trim(std::string& str) {
	rtrim(str);
	ltrim(str);
}

void ConsoleIO::ltrim(const std::string& str) {
	std::string toReturn = str;
	toReturn.erase(0, toReturn.find_first_not_of(" \t\n\r\f\v"));
	return toReturn;
}

void ConsoleIO::rtrim(const std::string& str) {
	std::string toReturn = str;
	toReturn.erase(toReturn.find_last_not_of(" \t\n\r\f\v") + 1);
	return toReturn;
}

void ConsoleIO::trim(const std::string& str) {
	std::string toReturn = str;
	rtrim(toReturn);
	ltrim(toReturn);
	return toReturn;
}

std::string ConsoleIO::get_log_timestamp()
{
	auto now = floor<std::chrono::milliseconds>(std::chrono::system_clock::now());
	return std::format("{:%Y-%m-%d %H:%M:%S}Z", now);
}
