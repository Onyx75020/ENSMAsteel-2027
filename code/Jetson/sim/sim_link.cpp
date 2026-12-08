#include "sim_link.hpp"

namespace ens {

SimLink::SimLink(const Config& cfg, LogLevel level) : cfg_(cfg), logger_("sim_link", level) {}
SimLink::~SimLink() { disconnect(); }

Result SimLink::connect() {
    // TODO(16 févr) : lancer physicsLoop.
    return Result::Ok;
}

void SimLink::disconnect() { /* TODO(16 févr) */ }
bool SimLink::isConnected() const { return true; }

uint32_t SimLink::sendCommand(const Command& cmd) {
    // TODO(16 févr)
    (void)cmd;
    std::lock_guard<std::mutex> lock(mutex_);
    uint32_t id = next_id_++;
    commands_[id] = CommandStatus::Accepted;
    return id;
}

CommandStatus SimLink::commandStatus(uint32_t cmd_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = commands_.find(cmd_id);
    return it == commands_.end() ? CommandStatus::Unknown : it->second;
}

RobotState SimLink::state() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return state_;
}

Pose2D SimLink::truePose() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return true_pose_;
}

void SimLink::startMatch() { /* TODO(16 févr) : match_time_s = 0, MATCH_STARTED.emit() */ }

void SimLink::physicsLoop() {
    // TODO(16 févr) : intégrer la cinématique, ajouter du bruit d'odométrie (glissement chenilles),
    // passer les ordres en Done, faire avancer le chrono.
}

}  // namespace ens
