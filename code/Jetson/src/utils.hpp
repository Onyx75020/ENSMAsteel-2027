#pragma once
// Outils communs : codes retour, Logger, Signal.
// Repris du code UAV (utils.py), traduit en C++.

#include <functional>
#include <mutex>
#include <string>
#include <vector>
#include <fstream>

namespace ens {

// Équivalent des -1 / 0 / 1 du code UAV.
enum class Result { Error = -1, Rejected = 0, Ok = 1 };

enum class LogLevel { Spam = 0, Debug, Info, Warn, Error };

LogLevel parseLogLevel(const std::string& name);

// Un Logger par module. Le fichier de log est partagé et ouvert une seule fois.
class Logger {
public:
    Logger(std::string name, LogLevel level);

    void spam(const std::string& msg);
    void debug(const std::string& msg);
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void error(const std::string& msg);

    // Appelé une fois au démarrage par main.
    static Result openFile(const std::string& dir);
    static void closeFile();

private:
    void log(LogLevel level, const std::string& msg);

    std::string name_;
    LogLevel level_;
    static std::ofstream file_; //fichier pour les log
    static std::mutex file_mutex_; //mutex pour l'accès au fichier
};

// Signal thread-safe : remplace pyqtSignal. connect() puis emit().
template <typename... Args>
class Signal {
public:
    using Slot = std::function<void(Args...)>;

    void connect(Slot slot) {
        std::lock_guard<std::mutex> lock(mutex_);
        slots_.push_back(std::move(slot));
    }

    void emit(Args... args) {
        std::vector<Slot> copy;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            copy = slots_;
        }
        for (auto& slot : copy) slot(args...);
    }

private:
    std::mutex mutex_;
    std::vector<Slot> slots_;
};

double clamp(double value, double min_value, double max_value);

}  // namespace ens
