#pragma once

#include <string_view>
#include <span>
#include <variant>
#include <string>
#include <vector>
#include <functional>

#include "Core/typing.h"

namespace ConsoleIO {
    namespace Command {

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

#define COMMAND_CALLBACK_SIGNATURE [this](std::span<const ConsoleIO::Command::SCommandArgument> params, const ConsoleIO::Command::SCommand* myCmd)
#define ENUM_OPTIONS(name, ...) static constexpr std::string_view name[] = { __VA_ARGS__ }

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
    }
}