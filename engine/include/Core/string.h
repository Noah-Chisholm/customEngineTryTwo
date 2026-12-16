#pragma once

#include <string>
#include <charconv>

namespace Core {
	namespace String {
		void ltrim(std::string& str);

		void rtrim(std::string& str);

		void trim(std::string& str);

		std::string ltrim(const std::string& str);

		std::string rtrim(const std::string& str);

		std::string trim(const std::string& str);

		template<typename T>
		bool stringToNum(const std::string& toExtract, T& toPopulate) {
			T value;
			auto [ptr, error] = std::from_chars(toExtract.data(), toExtract.data() + toExtract.size(), value);

			if (error == std::errc{} && ptr == toExtract.data() + toExtract.size()) {
				toPopulate = value;
				return true;
			}
			return false;
		}
	}
}