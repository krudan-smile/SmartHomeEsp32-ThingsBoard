#ifndef LOGGER_SERVICE_H
#define LOGGER_SERVICE_H

#include <Arduino.h>

enum class LogLevel : uint8_t
{
    DEBUG = 0,
    INFO,
    WARNING,
    ERROR
};

class LoggerService
{
public:
    void begin(uint32_t baudrate = 115200);
    void debug(const char* message);
    void info(const char* message);
    void warning(const char* message);
    void error(const char* message);
    void setLevel(LogLevel level);
    LogLevel getLevel() const;

private:
    LogLevel currentLevel = LogLevel::INFO;
    void print(LogLevel level, const char* message);
    const char* levelName(LogLevel level);
};

extern LoggerService Logger;

#endif
