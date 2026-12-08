#pragma once
// Robot simulé : même interface que SerialLink. Le code du robot ne voit pas la différence.

#include <atomic>
#include <map>
#include <mutex>
#include <thread>

#include "robot_link.hpp"

namespace ens {

class SimLink : public RobotLink {
public:
    SimLink(const Config& cfg, LogLevel level);
    ~SimLink() override;

    Result connect() override;
    void disconnect() override;
    bool isConnected() const override;
    uint32_t sendCommand(const Command& cmd) override;
    CommandStatus commandStatus(uint32_t cmd_id) const override;
    RobotState state() const override;

    // Accès simulation (tests, rendu)
    Pose2D truePose() const;
    void startMatch();  // simule la tirette

private:
    void physicsLoop();  // cinématique simple, exécution des ordres, chrono

    const Config& cfg_;
    Logger logger_;
    std::thread thread_;
    std::atomic<bool> running_{false};
    mutable std::mutex mutex_;
    RobotState state_;
    Pose2D true_pose_;
    std::map<uint32_t, CommandStatus> commands_;
    uint32_t next_id_ = 1;
};

}  // namespace ens
