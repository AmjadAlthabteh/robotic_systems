#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <mutex>
#include <memory>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Logger {
private:
    static std::unique_ptr<Logger> instance;
    static std::mutex mutex;

    std::ofstream logFile;
    std::ofstream dataFile;
    LogLevel minLevel;
    bool consoleOutput;
    bool fileOutput;
    std::string logDirectory;

    Logger();

public:
    ~Logger();

    std::string getCurrentTimestamp() const;
    std::string levelToString(LogLevel level) const;
    std::string getColorCode(LogLevel level) const;
    std::string resetColor() const;

public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& getInstance();

    void initialize(const std::string& logDir = "logs");
    void setMinLevel(LogLevel level);
    void setConsoleOutput(bool enabled);
    void setFileOutput(bool enabled);

    void log(LogLevel level, const std::string& message);
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    void critical(const std::string& message);

    void logData(const std::string& dataType, const std::string& data);
    void logTelemetry(double battery, double speed, double x, double y, double heading);
    void logPerformance(const std::string& metric, double value);

    void flush();
};

// Convenience macros
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg)
#define LOG_INFO(msg) Logger::getInstance().info(msg)
#define LOG_WARNING(msg) Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) Logger::getInstance().error(msg)
#define LOG_CRITICAL(msg) Logger::getInstance().critical(msg)
