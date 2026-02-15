#ifndef _LOG_H_
#define _LOG_H_

#define DISABLED 0
#define ERROR 1
#define INFO 2
#define WARNING 3
#define DEBUG 4
#define CURRENT_LOG_LEVEL DISABLED
#define LOG_FILE "CUESDK_2015.log"

#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <stdexcept>

template<typename ... Args>
std::string string_format(const std::string& format, Args ... args)
{
    int size_s = std::snprintf(nullptr, 0, format.c_str(), args ...) + 1; // Extra space for '\0'
    if (size_s <= 0) {
        return "";
    }

    auto size = static_cast<size_t>(size_s);
    std::unique_ptr<char[]> buf(new char[size]);
    std::snprintf(buf.get(), size, format.c_str(), args ...);
    return std::string(buf.get(), buf.get() + size - 1); // We don't want the '\0' inside
}

template<typename ... Args>
void log(const std::string& format, Args ... args)
{
    std::ofstream log(LOG_FILE, std::ios_base::app | std::ios_base::out);
    log << string_format(format, args ...) << std::endl;
}

template<typename ... Args>
void log(int logLevel, const std::string& format, Args ... args) {
    if (CURRENT_LOG_LEVEL >= logLevel) {
        log(format, args ...);
    }
}

template<typename ... Args>
void error(const std::string& format, Args ... args)
{
    log(ERROR, format, args ...);
}

template<typename ... Args>
void info(const std::string& format, Args ... args)
{
    log(INFO, format, args ...);
}

template<typename ... Args>
void warning(const std::string& format, Args ... args)
{
    log(WARNING, format, args ...);
}

template<typename ... Args>
void debug(const std::string& format, Args ... args)
{
    log(DEBUG, format, args ...);
}

void initLog();

#endif