#include "robot_link.hpp"

namespace ens {

SerialLink::SerialLink(const RobotLinkConfig& cfg, LogLevel level, ThreadWatchdog& watchdog)
    : cfg_(cfg), logger_("robot_link", level), watchdog_(watchdog) {}

SerialLink::~SerialLink() { disconnect(); }

Result SerialLink::connect() {
    // TODO(1 déc) : ouvrir les 2 ports, lancer 2 readerLoop + heartbeatLoop,
    // enregistrer les 3 threads auprès du watchdog.
    return Result::Error;
}

void SerialLink::disconnect() {
    // TODO(1 déc) : running_ = false, join des threads, fermer les ports.
}

bool SerialLink::isConnected() const {
    // TODO(1 déc) : les deux cartes ont parlé depuis moins de link_timeout_ms.
    return false;
}

uint32_t SerialLink::sendCommand(const Command& cmd) {
    // TODO(1 déc) : attribuer un id, encoder, écrire sous write_mutex, stocker dans commands_.
    (void)cmd;
    return 0;
}

CommandStatus SerialLink::commandStatus(uint32_t cmd_id) const {
    // TODO(1 déc)
    (void)cmd_id;
    return CommandStatus::Unknown;
}

RobotState SerialLink::state() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return state_;
}

void SerialLink::readerLoop(Board board) {
    // TODO(1 déc) : while running_ : read -> decoder.feed -> handleFrame pour chaque trame,
    // watchdog_.heartbeat(...).
    (void)board;
}

void SerialLink::heartbeatLoop() {
    // TODO(1 déc) : toutes les heartbeat_period_ms : envoyer Heartbeat, checkTimeouts(),
    // émettre CONNECTION_LOST si une carte se tait plus de link_timeout_ms.
}

void SerialLink::handleFrame(Board board, const protocol::Frame& frame) {
    // TODO(1 déc) : état robot -> state_ ; statut d'ordre -> commands_ + signaux ;
    // détection du lancement du match -> MATCH_STARTED.
    (void)board;
    (void)frame;
}

void SerialLink::checkTimeouts() {
    // TODO(1 déc)
}

SerialLink::Port& SerialLink::port(Board board) { return board == Board::Base ? base_ : actuator_; }

}  // namespace ens
