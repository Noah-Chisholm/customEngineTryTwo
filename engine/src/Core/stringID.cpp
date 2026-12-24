#include "Core/stringID.h"

using namespace Core;

StringID::StringID(std::string_view text) : id(registerText(hashText(text), text)) {
}

Core::StringID::StringID(const char* text) : StringID(std::string_view(text)) {
}

Core::StringID::StringID() {
    id = 0;
}

StringID::hashID StringID::registerText(hashID id, std::string_view text) {
    while (true) {
        if (id == 0) ++id;

        auto [it, inserted] = idMap.try_emplace(id, text);

        if (inserted || it->second == text)
            return id;

        ++id;
    }
}

StringID::hashID StringID::hashText(std::string_view toHash) {
    hashID hash = OFFSET;

    for (unsigned char c : toHash) {
        hash ^= c;
        hash *= PRIME;
    }
    if (hash == 0) hash = 1;
    return hash;
}

std::string_view Core::StringID::getString() const {
    auto it = idMap.find(id);

    if (it == idMap.end())
        return {};

    return it->second;
}

bool Core::StringID::operator==(const StringID& other) const
{
    return id == other.id;
}

bool Core::StringID::isInitilized() const
{
    return id != 0;
}
