#include "watchdog.hpp"

#include <chrono>

namespace ens {

TimeMs nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

ThreadWatchdog::ThreadWatchdog(const WatchdogConfig& cfg) : cfg_(cfg), logger_("watchdog", LogLevel::Info) {}
ThreadWatchdog::~ThreadWatchdog() { stop(); }

void ThreadWatchdog::registerThread(const std::string& name) {
    // TODO(1 déc) : ajouter avec last_beat = maintenant.
    (void)name;
}

void ThreadWatchdog::heartbeat(const std::string& name) {
    // TODO(1 déc) : mettre à jour last_beat_ms_[name] sous mutex.
    (void)name;
}

Result ThreadWatchdog::start() {
    // TODO(1 déc) : lancer thread_ sur loop().
    return Result::Ok;
}

void ThreadWatchdog::stop() {
    // TODO(1 déc) : running_ = false, join.
}

void ThreadWatchdog::loop() {
    // TODO(1 déc) : toutes les check_period_s, émettre THREAD_DEAD pour chaque thread muet > max_silence_s.
}

}  // namespace ens
