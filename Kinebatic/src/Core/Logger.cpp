#include <Core/Logger.h>
#include <iostream>
#include <Window.h>

namespace KBT {
    enum class LogColour {
        Info = 7,
        Warning = 6,
        Error = 4
    };

    void SetConsoleColour(LogColour colour) {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(
            console,
            static_cast<WORD>(colour)
        );
    }

    void Logger::Info(const std::string& message, const char* file, int line)
    {
        SetConsoleColour(LogColour::Info);

        std::cout << "[INFO] "
            << message
            << " (" << file << ":" << line << ")\n";

        SetConsoleColour(LogColour::Info);
    }

    void Logger::Warning(const std::string& message, const char* file, int line)
    {
        SetConsoleColour(LogColour::Warning);

        std::cout << "[WARNING] "
            << message
            << " (" << file << ":" << line << ")\n";

        SetConsoleColour(LogColour::Info);
    }

    void Logger::Error(const std::string& message, const char* file, int line)
    {
        SetConsoleColour(LogColour::Error);

        std::cerr << "[ERROR] "
            << message
            << " (" << file << ":" << line << ")\n";

        SetConsoleColour(LogColour::Info);
    }
}