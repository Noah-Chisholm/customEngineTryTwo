#pragma once

#include <iostream>
#include <string>
#include <format>
#include <charconv>

#include "Core/typing.h"

namespace ConsoleIO {
	void printLn(std::string toPrint);
	void print(std::string toPrint);
	void log(std::string toPrint, ELogType type);
    template<typename... Args>
    void logFormatted(std::format_string<Args...> toPrint, ELogType type, Args&&... args) {
        std::string toPrintFormatted = std::format(toPrint, std::forward<Args>(args)...);

        log(toPrintFormatted, type);
    }

    void ltrim(std::string& str);

    void rtrim(std::string& str);

    void trim(std::string& str);

	void ltrim(const std::string& str);

	void rtrim(const std::string& str);

	void trim(const std::string& str);

	template<typename T>
	bool stringToNum(const std::string& toExtract, T& toPopulate) {
		trim(toExtract);
		T value;
		auto [ptr, error] = std::from_chars(toExtract.data(), toExtract.data() + toExtract.size(), value);

		if (error == std::errc{} && ptr == toExtract.data() + toExtract.size()) {
			toPopulate = value;
			return true;
		}
		return false;
	}

    std::string get_log_timestamp();
};