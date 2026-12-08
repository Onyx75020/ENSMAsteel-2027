#include "utils.hpp"
#include <iostream>
#include <ctime>
#include <filesystem>

namespace ens {

std::ofstream Logger::file_;
std::mutex Logger::file_mutex_;

LogLevel parseLogLevel(const std::string& name) {
    if (name == "SPAM") return LogLevel::Spam;
    if (name == "DEBUG") return LogLevel::Debug;
    if (name == "INFO") return LogLevel::Info;
    if (name == "WARN") return LogLevel::Warn;
    if (name == "ERROR") return LogLevel::Error;
    return LogLevel::Info;
}

Logger::Logger(std::string name, LogLevel level) : name_(std::move(name)), level_(level) {}

void Logger::spam(const std::string& msg) { log(LogLevel::Spam, msg); }
void Logger::debug(const std::string& msg) { log(LogLevel::Debug, msg); }
void Logger::info(const std::string& msg) { log(LogLevel::Info, msg); }
void Logger::warn(const std::string& msg) { log(LogLevel::Warn, msg); }
void Logger::error(const std::string& msg) { log(LogLevel::Error, msg); }

Result Logger::openFile(const std::string& dir) {
    std::filesystem::create_directories(dir);          // crée logs/ s'il n'existe pas

    char date[32];                                      // nom du fichier = date et heure
    std::time_t now = std::time(nullptr);
    std::strftime(date, sizeof(date), "%Y-%m-%d_%H-%M-%S", std::localtime(&now));

    std::lock_guard<std::mutex> lock(file_mutex_);
    file_.open(dir + "/" + date + ".log");
    return file_.is_open() ? Result::Ok : Result::Error;
}

void Logger::closeFile() {
    std::lock_guard<std::mutex> lock(file_mutex_);
    if (file_.is_open()) file_.close();
}

void Logger::log(LogLevel level, const std::string& msg) {
    if (level < level_) return;
    std::string tag;
    if (level == LogLevel::Spam) tag = "SPAM";
    if (level == LogLevel::Debug) tag = "DEBUG";
    if (level == LogLevel::Info) tag = "INFO";
    if (level == LogLevel::Warn) tag = "WARN";
    if (level == LogLevel::Error) tag = "ERROR";
    std::cout << "[" << tag << "] " << name_ << ": " << msg << std::endl; 
    std::lock_guard<std::mutex> lock(file_mutex_);
    if (file_.is_open()) file_ << "[" << tag << "](" << name_ << ") " << msg << std::endl;
}

double clamp(double value, double min_value, double max_value) {
    // TODO(10 nov)
    (void)min_value;
    (void)max_value;
    return std::max(min_value, std::min(value, max_value));
}

}  // namespace ens
