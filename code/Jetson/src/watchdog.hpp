#pragma once
// Surveille que chaque thread donne signe de vie (équivalent __threadWhatdog de l'UAV).

#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <thread>

#include "config.hpp"
#include "types.hpp"
#include "utils.hpp"

namespace ens {

class ThreadWatchdog {
public:
    explicit ThreadWatchdog(const WatchdogConfig& cfg);
    ~ThreadWatchdog();

    void registerThread(const std::string& name);
    void heartbeat(const std::string& name);  // appelé dans la boucle de chaque thread

    Result start();
    void stop();

    Signal<std::string> THREAD_DEAD;  // nom du thread muet

private:
    void loop();

    WatchdogConfig cfg_;
    Logger logger_;
    std::mutex mutex_;
    std::map<std::string, TimeMs> last_beat_ms_;
    std::atomic<bool> running_{false};
    std::thread thread_;
};

TimeMs nowMs();  // horloge monotone

}  // namespace ens
