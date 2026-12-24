#include "ConsoleIO/logging.h"

#include <chrono>

using namespace ConsoleIO;

void ConsoleIO::log(std::string toPrint, ELogType type) {
	std::cout << "\x1b[2K\r";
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

std::string ConsoleIO::get_log_timestamp()
{
	auto now = floor<std::chrono::milliseconds>(std::chrono::system_clock::now());
	return std::format("{:%Y-%m-%d %H:%M:%S}Z", now);
}
