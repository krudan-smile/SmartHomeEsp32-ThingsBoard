#include "services/LoggerService.h"

LoggerService Logger;

void LoggerService::begin(uint32_t baudrate)
{
    Serial.begin(baudrate);
    delay(100);
    Serial.println();
    Serial.println("===== SmartHomeESP32 Logger =====");
}

void LoggerService::debug(const char* message) { print(LogLevel::DEBUG, message); }
void LoggerService::info(const char* message) { print(LogLevel::INFO, message); }
void LoggerService::warning(const char* message) { print(LogLevel::WARNING, message); }
void LoggerService::error(const char* message) { print(LogLevel::ERROR, message); }

void LoggerService::setLevel(LogLevel level) { currentLevel = level; }
LogLevel LoggerService::getLevel() const { return currentLevel; }

void LoggerService::print(LogLevel level, const char* message)
{
    if (message == nullptr || level < currentLevel)
        return;

    Serial.print('[');
    Serial.print(millis());
    Serial.print("] [");
    Serial.print(levelName(level));
    Serial.print("] ");
    Serial.println(message);
}

const char* LoggerService::levelName(LogLevel level)
{
    switch (level)
    {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}
