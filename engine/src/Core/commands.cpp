#include "ConsoleIO/commands.h"
#include "ConsoleIO/logging.h"

#include <format>

using namespace ConsoleIO::Command;

std::string_view ConsoleIO::Command::EDataTypeToStr(EDataType type) {
    switch (type)
    {
    case EDataType::FLOAT:     return "FLOAT";
    case EDataType::DOUBLE:    return "DOUBLE";
    case EDataType::BYTE:      return "BYTE";
    case EDataType::UBYTE:     return "UNSIGNED BYTE";
    case EDataType::HALFWORD:  return "SHORT";
    case EDataType::UHALFWORD: return "UNSIGNED SHORT";
    case EDataType::INT:       return "INT";
    case EDataType::UINT:      return "UNSIGNED INT";
    case EDataType::LONG:      return "LONG";
    case EDataType::ULONG:     return "UNSIGNED LONG";
    case EDataType::ENUM:      return "ENUM";
    case EDataType::STRING:    return "STRING";
    }

    ConsoleIO::logFormatted(
        "Could not convert EDataType value of {} to a string!",
        ConsoleIO::ELogType::WARNING_LOW,
        static_cast<int>(type)
    );

    return "UNKNOWN";
}

std::string SCommandParam::shortHandUsage() const {
    std::string toReturn;

    if (type == EDataType::ENUM) {
        bool first = true;

        for (const std::string_view e : enumOptions) {
            if (!first)
                toReturn += " | ";

            toReturn += e;
            first = false;
        }
    }
    else {
        toReturn = name;
    }

    toReturn = std::format("<{}>", toReturn);

    if (type == EDataType::STRING)
        toReturn = std::format("\"{}\"", toReturn);

    if (listable)
        toReturn = std::format("({},...)", toReturn);

    if (optional)
        toReturn = std::format("[{}]", toReturn);

    return toReturn;
}

std::string SCommandParam::usage() const {
    std::string toReturn = name + '\t';

    toReturn += EDataTypeToStr(type);

    if (listable)
        toReturn += ", LIST";

    if (optional)
        toReturn += ", OPTIONAL";

    toReturn += "\n\t\t";
    toReturn += desc;

    if (type == EDataType::ENUM) {
        toReturn += "\n\t\t Values: ";

        bool first = true;

        for (const std::string_view e : enumOptions) {
            if (!first)
                toReturn += ", ";

            toReturn += e;
            first = false;
        }
    }

    return toReturn;
}

std::string SCommandParam::enumValues() const
{
    std::string toReturn = "";

    bool first = true;

    for (const std::string_view e : enumOptions) {
        if (!first)
            toReturn += ", ";

        toReturn += e;

        first = false;
    }
    return toReturn;
}

// SCommand

std::string SCommand::nameString() const {
    return std::format("{} - {}", base, desc);
}

std::string SCommand::usageString() const {
    std::string toReturn = base;

    for (const SCommandParam& p : params) {
        toReturn += ' ';
        toReturn += p.shortHandUsage();
    }

    return toReturn;
}

std::string SCommand::argsListString() const {
    std::string toReturn;
    bool first = true;

    for (const SCommandParam& p : params) {
        if (!toReturn.empty())
            toReturn += "\n\n";

        if (!first)
            toReturn += '\t';

        toReturn += p.usage();
        first = false;
    }

    return toReturn;
}

std::string SCommand::helpString() const {
    return std::format(
        R"(NAME
	{}
USAGE
	{}
ARGUMENTS
	{}
)",
nameString(),
usageString(),
argsListString()
);
}

std::string SCommand::dump() const {
    std::string toReturn = std::format(
        R"(SCommand {{
    base: "{}",
    desc: "{}",
    params: [)", base, desc);

    bool firstParam = true;

    for (const SCommandParam& p : params) {
        if (!firstParam)
            toReturn += ",";

        firstParam = false;

        toReturn += std::format(
            R"(
        SCommandParam {{
            name: "{}",
            desc: "{}",
            optional: {},
            listable: {},
            type: {})",
            p.name,
            p.desc,
            p.optional,
            p.listable,
            EDataTypeToStr(p.type));

        if (p.type == EDataType::ENUM) {
            toReturn += ",\n            enumOptions: [";

            bool first = true;

            for (const std::string_view e : p.enumOptions) {
                if (!first)
                    toReturn += ", ";

                toReturn += '"';
                toReturn += e;
                toReturn += '"';

                first = false;
            }

            toReturn += "]";
        }

        toReturn += "\n        }";
    }

    toReturn += "\n    ]\n}";

    return toReturn;
}