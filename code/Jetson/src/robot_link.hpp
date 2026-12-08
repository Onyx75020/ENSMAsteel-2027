#pragma once
// Interface vers le robot. Deux implémentations, même API :
//   SerialLink (vrai robot : carte base + carte actionneurs mère)
//   SimLink    (simulation, dans sim/)
// Le reste du code ne connaît que RobotLink.

#include <atomic>
#include <map>
#include <mutex>
#include <thread>

#include "config.hpp"
#include "protocol.hpp"
#include "serial_port.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "watchdog.hpp"

namespace ens {

class RobotLink {
public:
    virtual ~RobotLink() = default;

    virtual Result connect() = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;

    // Envoie un ordre, retourne son identifiant (0 si refusé).
    virtual uint32_t sendCommand(const Command& cmd) = 0;
    virtual CommandStatus commandStatus(uint32_t cmd_id) const = 0;

    // Dernier état connu (copie, thread-safe).
    virtual RobotState state() const = 0;

    Signal<> CONNECTION_LOST;
    Signal<uint32_t> COMMAND_DONE;
    Signal<uint32_t, CommandStatus> COMMAND_FAILED;
    Signal<> MATCH_STARTED;  // tirette
};

class SerialLink : public RobotLink {
public:
    SerialLink(const RobotLinkConfig& cfg, LogLevel level, ThreadWatchdog& watchdog);
    ~SerialLink() override;

    Result connect() override;
    void disconnect() override;
    bool isConnected() const override;

    uint32_t sendCommand(const Command& cmd) override;
    CommandStatus commandStatus(uint32_t cmd_id) const override;
    RobotState state() const override;

private:
    struct Port {
        SerialPort serial;
        protocol::Decoder decoder;
        std::thread reader;
        uint8_t next_seq = 0;
        TimeMs last_rx_ms = 0;
        std::mutex write_mutex;  // un seul écrivain à la fois
    };

    void readerLoop(Board board);      // 1 thread par port : le SEUL lecteur de ce port
    void heartbeatLoop();              // envoie un heartbeat à chaque carte, détecte la perte de lien
    void handleFrame(Board board, const protocol::Frame& frame);
    void checkTimeouts();              // ordres sans réponse -> Timeout, renvoi jusqu'à max_retries
    Port& port(Board board);

    RobotLinkConfig cfg_;
    Logger logger_;
    ThreadWatchdog& watchdog_;

    Port base_;
    Port actuator_;
    std::thread heartbeat_thread_;
    std::atomic<bool> running_{false};

    mutable std::mutex state_mutex_;   // équivalent stateAccessLock
    RobotState state_;

    mutable std::mutex commands_mutex_;
    struct Pending { Command cmd; CommandStatus status; TimeMs sent_ms; int retries; };
    std::map<uint32_t, Pending> commands_;
    std::atomic<uint32_t> next_cmd_id_{1};
};

}  // namespace ens
