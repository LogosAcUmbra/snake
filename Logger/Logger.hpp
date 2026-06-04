#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>
#include <string_view>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <typeindex>
#include <unordered_map>
#include <mutex>


class Logger {
public:
    enum LogLevel {
        DEBUG,
        INFO,
        WARNING_LOW,
        WARNING_MID,
        WARNING_HIGH,
        ERROR
    };
    
    class SeeAbove : public std::exception {
        std::string msg_;
        public:
            inline explicit SeeAbove(
                const std::string& message
            ) : msg_("<SeeAbove> " + message) {}

            inline const char* what() const noexcept override {
                return msg_.c_str();
            }
    };

private:
    struct ClassInitializer {
        ClassInitializer();
    };
    static inline ClassInitializer s_initializer;
private:
    class LogBuffer {
        private:
            std::string m_data;
            std::mutex m_mutex;
        public:
            LogBuffer();
            std::string_view getData();
            LogBuffer& append(std::string_view sv);
            std::string pop();
            // Caution: Please call finishDelayPop when u don't need the data anymore
            std::string_view delayPop();
            void finishDelayPop();
            bool empty();
    };
    
private:

    static inline std::mutex s_logtofile_mutex;

    static inline bool s_delay_log = false;
    
    static inline std::tm s_log_buffer_start_tm;

    static inline double s_logfile_max_size = 1e8;

private:
    template <typename T>
    static T& getStaticInstance();

    static LogBuffer& s_logBuffer();
    // Map from type_info to string for type names
    static std::unordered_map<std::type_index, std::string>& s_typeidToStrMap();

private:
    static void initTypeidToStrMap(std::unordered_map<std::type_index, std::string>& m);

    // Private helper
    static std::string helperFormatMsg(std::string_view where, std::string_view what, LogLevel lev, const std::tm *tm);
    // Private helper: log to file
    // thread safty held by using lock_guard
    static void helperLogToFile(std::string_view file_name, std::string_view message);
    // Private helper: log level to string
    // Log levels are ordered from least severe (DEBUG) to most severe (ERROR).
    static std::string logLevelToString(LogLevel lev, bool add_sqbrackets = true);
    
    static void logDos(std::string_view where, std::string_view what, LogLevel lev, bool add_timestamp);

    static std::tm helperGetTime();
    static std::string helperGenFileName(const std::tm& t);
    static std::string helperGenTimestamp(const std::tm& t);

public:

    static inline LogLevel log_level_threshold = LogLevel::INFO;
    static inline size_t s_num_of_indent_spaces = 4;

public:
    // static void log(const std::string& where, const std::string& what, const LogLevel& lev, bool add_timestamp = true);
    
    // static void log(const std::stringstream& where, const std::stringstream& what, const LogLevel& lev, bool add_timestamp = true);
    
    static void log(std::string_view where, std::string_view what, LogLevel lev, bool add_timestamp = true);

    static void start_run(const std::string& message = "");

    template <typename ExceptionType = std::runtime_error>
    [[noreturn]] static void log_and_throw(std::string_view where, std::string_view what);

    template <typename ExceptionType = std::runtime_error>
    [[noreturn]] static void logAndThrow(std::string_view where, std::string_view what);

    // template <typename ExceptionType = std::runtime_error>
    // [[noreturn]] static void logAndThrow(const std::stringstream& where, const std::stringstream& what);

    static void flush();
    static void setDelayLog(bool new_delay_log);

    template <typename ExceptionT>
    static void addTypeStringBond(const std::string& correspond_str);

    template <typename ExceptionT>
    static std::string getCorrespondStrOfType();

}; // class Logger

#include "Logger.inl" // For template implementation

#endif // LOGGER_HPP