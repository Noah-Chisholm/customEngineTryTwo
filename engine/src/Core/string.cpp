#include "Core/string.h"

void Core::String::ltrim(std::string& str) {
	str.erase(0, str.find_first_not_of(" \t\n\r\f\v"));
}

void Core::String::rtrim(std::string& str) {
	str.erase(str.find_last_not_of(" \t\n\r\f\v") + 1);
}

void Core::String::trim(std::string& str) {
	rtrim(str);
	ltrim(str);
}

std::string Core::String::ltrim(const std::string& str) {
	std::string toReturn = str;
	toReturn.erase(0, toReturn.find_first_not_of(" \t\n\r\f\v"));
	return toReturn;
}

std::string Core::String::rtrim(const std::string& str) {
	std::string toReturn = str;
	toReturn.erase(toReturn.find_last_not_of(" \t\n\r\f\v") + 1);
	return toReturn;
}

std::string Core::String::trim(const std::string& str) {
	std::string toReturn = str;
	rtrim(toReturn);
	ltrim(toReturn);
	return toReturn;
}