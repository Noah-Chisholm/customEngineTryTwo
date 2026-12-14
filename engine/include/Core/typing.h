#pragma once

#include <chrono>
#include <span>
#include <cstdint>
#include <cstddef>
#include <string>
#include <string_view>
#include <functional>
#include <vector>
#include <variant>

// Time profiling
using TimeMs = std::chrono::milliseconds;

// Common
using uint8 = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;

using int8 = std::int8_t;
using int16 = std::int16_t;
using int32 = std::int32_t;
using int64 = std::int64_t;

using arrIdx = std::size_t;

// Services
using ServiceID = uint32;

// ConsoleIO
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

enum class ECharacterType {
    CTRL,
    PRINTABLE,
    EXTENDED,
    UNHANDLED
};

enum class EDataType {
    FLOAT,
    DOUBLE,
    BYTE,
    UBYTE,
    HALFWORD,
    UHALFWORD,
    INT,
    UINT,
    LONG,
    ULONG,
    ENUM,
    STRING,
    UNINITILIZED
};

std::string_view EDataTypeToStr(EDataType type);

struct SCommandParam {
    std::string name = "";
    std::string desc = "";
    EDataType type = EDataType::UNINITILIZED;
    bool optional = false;
    bool listable = false;

    std::span<const std::string_view> enumOptions{};

    std::string shortHandUsage() const;
    std::string usage() const;
    std::string enumValues() const;
};

using CommandValue = std::variant<
    float, double,
    int8, uint8,
    int16, uint16,
    int32, uint32,
    int64, uint64,
    arrIdx,
    std::string
>;

using CommandArgument = std::variant<
    CommandValue,
    std::vector<CommandValue>
>;

struct SCommandArgument {
    CommandArgument data;
    std::string name;
};

struct SCommand {
    std::string base;
    std::string desc;
    std::vector<SCommandParam> params;
    std::function<void(std::span<const SCommandArgument>, const SCommand* myCmd)> toCall;

    std::string nameString() const;
    std::string usageString() const;
    std::string argsListString() const;
    std::string helpString() const;
    std::string dump() const;
};

#define COMMAND_CALLBACK_SIGNATURE [this](std::span<const SCommandArgument> params, const SCommand* myCmd)

template<EDataType Type>
using CommandValueType = std::variant_alternative_t<
    static_cast<arrIdx>(Type),
    CommandValue
>;

template<EDataType Type>
CommandValueType<Type> unpackCommandArgument(const SCommandArgument& toUnpack) {
    return std::get<static_cast<arrIdx>(Type)>(std::get<CommandValue>(toUnpack.data));
}

template<EDataType Type>
std::vector<CommandValueType<Type>> unpackCommandArgumentList(const SCommandArgument& toUnpack) {
    const auto& uncastedList = std::get<std::vector<CommandValue>>(toUnpack.data);

    std::vector<CommandValueType<Type>> toReturn;
    toReturn.reserve(uncastedList.size());

    for (const CommandValue& v : uncastedList) {
        toReturn.push_back(std::get<static_cast<arrIdx>(Type)>(v));
    }

    return toReturn;
}