#include "Logger.hpp"
#include <iostream>
#include <filesystem>

std::unique_ptr<Logger> Logger::instance = nullptr;
std::mutex Logger::mutex;

Logger::Logger() : minLevel(LogLevel::DEBUG), consoleOutput(true), fileOutput(true) {}

Logger::~Logger() {
    if (logFile.is_open()) logFile.close();
    if (dataFile.is_open()) dataFile.close();
}

Logger& Logger::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (!instance) {
        instance.reset(new Logger());
    }
    return *instance;
}

void Logger::initialize(const std::string& logDir) {
    logDirectory = logDir;

    // Create logs directory if it doesn't exist
    std::filesystem::create_directories(logDirectory);

    // Open log files
    std::string timestamp = getCurrentTimestamp();
    std::string logFileName = logDirectory + "/robot_log_" + timestamp + ".txt";
    std::string dataFileName = logDirectory + "/robot_data_" + timestamp + ".csv";

    logFile.open(logFileName, std::ios::out | std::ios::app);
    dataFile.open(dataFileName, std::ios::out | std::ios::app);

    if (dataFile.is_open()) {
        dataFile << "Timestamp,Battery(kWh),Battery(%),Speed(m/s),PosX,PosY,Heading(deg),Obstacles\n";
    }

    info("Logger initialized - Log file: " + logFileName);
}

std::string Logger::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;

    std::stringstream ss;

    // Use localtime_s for MSVC, localtime_r for POSIX, or localtime for others
    #ifdef _MSC_VER
        std::tm timeInfo;
        localtime_s(&timeInfo, &time);
        ss << std::put_time(&timeInfo, "%Y-%m-%d_%H-%M-%S");
    #else
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d_%H-%M-%S");
    #endif

    ss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}

std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:    return "DEBUG";
        case LogLevel::INFO:     return "INFO";
        case LogLevel::WARNING:  return "WARNING";
        case LogLevel::ERROR:    return "ERROR";
        case LogLevel::CRITICAL: return "CRITICAL";
        default:                 return "UNKNOWN";
    }
}

std::string Logger::getColorCode(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:    return "\033[36m";  // Cyan
        case LogLevel::INFO:     return "\033[32m";  // Green
        case LogLevel::WARNING:  return "\033[33m";  // Yellow
        case LogLevel::ERROR:    return "\033[31m";  // Red
        case LogLevel::CRITICAL: return "\033[35m";  // Magenta
        default:                 return "";
    }
}

std::string Logger::resetColor() const {
    return "\033[0m";
}

void Logger::setMinLevel(LogLevel level) {
    minLevel = level;
}

void Logger::setConsoleOutput(bool enabled) {
    consoleOutput = enabled;
}

void Logger::setFileOutput(bool enabled) {
    fileOutput = enabled;
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < minLevel) return;

    std::lock_guard<std::mutex> lock(mutex);

    std::string timestamp = getCurrentTimestamp();
    std::string levelStr = levelToString(level);

    std::stringstream logEntry;
    logEntry << "[" << timestamp << "] [" << levelStr << "] " << message;

    // Console output
    if (consoleOutput) {
        std::cout << getColorCode(level) << logEntry.str() << resetColor() << std::endl;
    }

    // File output
    if (fileOutput && logFile.is_open()) {
        logFile << logEntry.str() << std::endl;
        logFile.flush();
    }
}

void Logger::debug(const std::string& message) {
    log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}

void Logger::critical(const std::string& message) {
    log(LogLevel::CRITICAL, message);
}

void Logger::logData(const std::string& dataType, const std::string& data) {
    std::lock_guard<std::mutex> lock(mutex);
    if (dataFile.is_open()) {
        dataFile << getCurrentTimestamp() << "," << dataType << "," << data << std::endl;
        dataFile.flush();
    }
}

void Logger::logTelemetry(double battery, double speed, double x, double y, double heading) {
    std::lock_guard<std::mutex> lock(mutex);
    if (dataFile.is_open()) {
        dataFile << getCurrentTimestamp() << ","
                 << battery << "," << (battery / 0.864 * 100.0) << ","
                 << speed << "," << x << "," << y << "," << heading << ",0" << std::endl;
        dataFile.flush();
    }
}

void Logger::logPerformance(const std::string& metric, double value) {
    std::stringstream ss;
    ss << "Performance - " << metric << ": " << value;
    debug(ss.str());
}

void Logger::flush() {
    if (logFile.is_open()) logFile.flush();
    if (dataFile.is_open()) dataFile.flush();
}
