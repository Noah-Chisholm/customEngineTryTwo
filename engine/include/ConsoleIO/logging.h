#pragma once

#include <iostream>
#include <string>
#include <format>
#include <charconv>

#include "Core/typing.h"

namespace ConsoleIO {
    enum class ELogType {
        INFO,
        WARNING_LOW,
        WARNING_MEDIUM,
        WARNING_HIGH,
        ERROR_LOW,
        ERROR_MEDIUM,
        ERROR_HIGH,
        ERROR_CRITICAL
    };

	void log(std::string toPrint, ELogType type);
    template<typename... Args>
    void logFormatted(std::format_string<Args...> toPrint, ELogType type, Args&&... args) {
        std::string toPrintFormatted = std::format(toPrint, std::forward<Args>(args)...);

        log(toPrintFormatted, type);
    }

    std::string get_log_timestamp();
};