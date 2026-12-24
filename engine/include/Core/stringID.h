#pragma once

#include <string>
#include <string_view>
#include <unordered_map>

#include "Core/typing.h"

namespace Core {
    class StringID {
    public:
        using hashID = uint64;

        StringID(std::string_view text);
        StringID(const char* text);
        StringID();

        static hashID hashText(std::string_view toHash);

        std::string_view getString() const;

        bool operator==(const StringID& other) const;

        bool isInitilized() const;
    private:
        static hashID registerText(hashID id, std::string_view text);

        hashID id;

        inline static std::unordered_map<hashID, std::string> idMap;

        static constexpr hashID OFFSET = 1657729940568214861ULL;

        static constexpr hashID PRIME = 1099511628211ULL;

    };
}