#include "Logger.hpp"
#include "../Utils/StringUtils.hpp"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <ctime>
#include <string>
#include <string_view>
#include <unordered_map>
#include <typeinfo>
#include <typeindex>
#include <mutex>
#include <cassert>

// ClassInitializer

Logger::ClassInitializer::ClassInitializer() {
    static std::once_flag flag;
    std::call_once(flag, []() {
        initTypeidToStrMap(s_typeidToStrMap());
        s_logBuffer();
    });
}

// Private static members (wrapped in functions)

std::unordered_map<std::type_index, std::string>& Logger::s_typeidToStrMap() {
    return getStaticInstance<std::unordered_map<std::type_index, std::string>>();
}
Logger::LogBuffer& Logger::s_logBuffer() {
    return getStaticInstance<LogBuffer>();
}

// Private helper: initialize s_typeidToStrMap
void Logger::initTypeidToStrMap(std::unordered_map<std::type_index, std::string>& um) {
    um.reserve(16);

    um[typeid(std::runtime_error)] = "std::runtime_error";
    um[typeid(std::logic_error)] = "std::logic_error";
    um[typeid(std::domain_error)] = "std::domain_error";
    um[typeid(std::invalid_argument)] = "std::invalid_argument";
    um[typeid(std::out_of_range)] = "std::out_of_range";
    um[typeid(std::overflow_error)] = "std::overflow_error";
    um[typeid(std::underflow_error)] = "std::underflow_error";
    um[typeid(std::bad_alloc)] = "std::bad_alloc";
    um[typeid(std::bad_cast)] = "std::bad_cast";
    um[typeid(std::bad_typeid)] = "std::bad_typeid";
    um[typeid(std::exception)] = "std::exception";

    um[typeid(Logger::SeeAbove)] = "Logger::SeeAbove";
}

std::string Logger::helperFormatMsg(std::string_view where, std::string_view what, LogLevel lev, const std::tm *tm) {
    
    assert(!where.empty() && "where (type: std::string_view) cannot be empty/null");
    assert(!what.empty() && "what (type: std::string_view) cannot be empty/null");

    std::string log_entry;
    log_entry.reserve(256);
    log_entry
        .append((tm) ? helperGenTimestamp(*tm) : "[]")
        .append(" ")
        .append(logLevelToString(lev, true))
        .append("{\n") 
        .append(string_utils_ns::add_indent(where, s_num_of_indent_spaces))
        .append("\n")
        .append(string_utils_ns::add_indent(what, s_num_of_indent_spaces))
        .append("\n}\n\n");

    return log_entry;

}

void Logger::helperLogToFile(std::string_view file_name, std::string_view message) {

    std::lock_guard<std::mutex> lock(s_logtofile_mutex);
    static int num_of_same_name_files = 1;
    namespace fs = std::filesystem;
    fs::path log_path;
    log_path.concat("logs/").concat(file_name).concat(".log");
    
    try {
        std::error_code ec;
        uintmax_t file_size = fs::file_size(log_path, ec);
        if (!ec) {
            if (file_size > s_logfile_max_size) {
                log_path.replace_filename(
                    log_path.stem().string()
                    .append("_")
                    .append(std::to_string(++num_of_same_name_files))
                    .append(".log")
                );
            }
        }
        fs::create_directories(log_path.parent_path());
        std::ofstream log_file(log_path, std::ios_base::app);
        if (log_file.is_open()) {
            log_file << message << std::endl;
        } else {
            std::cerr << "Unable to open log file: " << log_path << std::endl;
        }
        log_file.flush();
    } catch (const std::exception& e) {
        std::cerr << "Failed to log to file: " << e.what() << std::endl;
        throw e;
    }
}

std::string Logger::logLevelToString(LogLevel lev, bool add_sqbrackets) {
    if (add_sqbrackets) {
        return "[" + logLevelToString(lev, false) + "]";
    }
    switch (lev) {
        case INFO: return "INFO";
        case WARNING_LOW: return "WARNING_LOW";
        case WARNING_MID: return "WARNING_MID";
        case WARNING_HIGH: return "*WARNING_HIGH";
        case ERROR: return "***ERROR***";
        case DEBUG: return "debug";
        default: return "UNKNOWN";
    }
}

std::tm Logger::helperGetTime() {
    const int YEAR_OFFSET = 1900;
    std::time_t now = std::time(nullptr);
    std::tm local_time;
    #ifdef _MSC_VER
        localtime_s(&local_time, &now);
    #else
        local_time = *std::localtime(&now);
    #endif
    local_time.tm_year += YEAR_OFFSET;
    local_time.tm_mon += 1;
    return local_time;
}

std::string Logger::helperGenFileName(const std::tm& t) {
    std::string s;
    s.reserve(10);
    s.append(std::to_string(t.tm_year))
        .append("/").append(std::to_string(t.tm_mon))
        .append("-").append(std::to_string(t.tm_mday));
    return s;
}

std::string Logger::helperGenTimestamp(const std::tm& t) {
    std::string s;
    s.reserve(10);
    s.append("[")
        .append(std::to_string(t.tm_hour))
        .append(":").append(std::to_string(t.tm_min))
        .append(":").append(std::to_string(t.tm_sec))
        .append("]");
    return s;
}

void Logger::logDos(std::string_view where, std::string_view what, LogLevel lev, bool add_timestamp) {
    
    if (lev < log_level_threshold) {
        return;
    }

    std::tm current_tm = helperGetTime();
    std::string log_entry 
        = helperFormatMsg(where, what, lev, (add_timestamp ? &current_tm : nullptr));
    
    if (s_delay_log) {
        s_logBuffer().append(log_entry);
        
        if (lev == ERROR) {
            flush();
        }
    } else {
        
        helperLogToFile(helperGenFileName(current_tm), log_entry);
        
    }
    return;
}

// public

void Logger::log(std::string_view where, std::string_view what, Logger::LogLevel lev, bool add_timestamp) {
    logDos(where, what, lev, add_timestamp);
}
// void Logger::log(const std::stringstream& where, const std::stringstream& what, const LogLevel& lev, bool add_timestamp) {
//     const std::string where_str = where.str();  // Extend lifetime
//     const std::string what_str = what.str();
//     logDos(where_str, what_str, lev, add_timestamp);
// }

void Logger::flush() {
    if (!s_logBuffer().empty()) {
        helperLogToFile(
            helperGenFileName(helperGetTime()), 
            s_logBuffer().delayPop()
        );
        s_logBuffer().finishDelayPop();
    }
}

void Logger::setDelayLog(bool new_isDelay) {
    if (new_isDelay == true) {
        s_delay_log = true;
        flush();
    } else {
        s_delay_log = false;
    }
}

void Logger::start_run(const std::string& message) {
    log(
        "",
        std::string(20, '-')
            + " << program started to run >> "
            + std::string(50, '-')
            + ((message == "") ? ("") : ("\n" + string_utils_ns::add_indent(message, 2))),
        INFO,
        true
    );
}

// Logger::LogBuffer related implementations

Logger::LogBuffer::LogBuffer() {
    m_data.reserve(1024*1024);
}

std::string_view Logger::LogBuffer::getData() {
    return std::string_view(m_data);
}

Logger::LogBuffer& Logger::LogBuffer::append(std::string_view sv) {
    std::lock_guard lock(m_mutex);
    m_data.append(sv);
    return *this;
}

bool Logger::LogBuffer::empty() {
    return m_data.empty();
}

std::string Logger::LogBuffer::pop() {
    std::lock_guard lock(m_mutex);
    std::string data = m_data;
    m_data.clear();
    return data;
}
std::string_view Logger::LogBuffer::delayPop() {
    m_mutex.lock();
    return std::string_view(m_data);
}

void Logger::LogBuffer::finishDelayPop() {
    if (m_mutex.try_lock()) {
        m_mutex.unlock();
        return;
    }
    m_data.clear();
    m_mutex.unlock();
}