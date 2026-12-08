#pragma once
// Enregistre l'état complet à chaque cycle (JSONL) pour rejouer un match et entraîner des modèles.
// Écriture dans un thread séparé : la boucle principale ne bloque jamais sur le disque.

#include <atomic>
#include <condition_variable>
#include <deque>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>

#include "config.hpp"
#include "strategy.hpp"
#include "types.hpp"
#include "world.hpp"

namespace ens {

struct CycleRecord {
    TimeMs t_ms = 0;
    WorldSnapshot world;
    Phase phase = Phase::Init;
    std::string task;
    std::vector<Command> commands_sent;
};

class Recorder {
public:
    Recorder(const RecorderConfig& cfg, LogLevel level);
    ~Recorder();

    Result start();   // ouvre logs/match_<date>.jsonl
    void stop();      // vide la file puis ferme
    void record(CycleRecord rec);  // non bloquant

private:
    void writerLoop();
    std::string toJson(const CycleRecord& rec) const;

    RecorderConfig cfg_;
    Logger logger_;
    std::ofstream file_;
    std::thread thread_;
    std::atomic<bool> running_{false};
    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<CycleRecord> queue_;
};

}  // namespace ens
