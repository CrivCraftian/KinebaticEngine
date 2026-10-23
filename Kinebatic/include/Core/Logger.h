#pragma once

#include <string>

namespace KBT {
	class Logger {
	public:
        static void Info(
            const std::string& message,
            const char* file,
            int line);

        static void Warning(
            const std::string& message,
            const char* file,
            int line);

        static void Error(
            const std::string& message,
            const char* file,
            int line);
	};
}

#define KBT_INFO(message) \
    KBT::Logger::Info(message, __FILE__, __LINE__)

#define KBT_WARN(message) \
    KBT::Logger::Warning(message, __FILE__, __LINE__)

#define KBT_ERROR(message) \
    KBT::Logger::Error(message, __FILE__, __LINE__)