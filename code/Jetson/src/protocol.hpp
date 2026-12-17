#pragma once
// Protocole série Jetson <-> cartes (base, actionneurs mère, filtre LiDAR).
// Pur calcul, aucune entrée/sortie : entièrement testable.
//
// Trame : [SYNC][LEN][SEQ][CMD_ID (4)][TYPE][PAYLOAD (LEN)][CRC16]
// Le format exact se fige le 17 nov avec les pôles base et actionneurs.

#include <cstdint>
#include <optional>
#include <vector>

#include "types.hpp"

namespace ens::protocol {

struct Frame {
    uint8_t seq = 0;
    uint32_t cmd_id = 0;
    uint8_t type = 0;
    std::vector<uint8_t> payload;
};

uint16_t crc16(const uint8_t* data, size_t len);

std::vector<uint8_t> encode(const Frame& frame);

// Décodeur à flux : on lui donne des octets au fil de l'eau, il sort les trames valides.
// Trames corrompues ou tronquées : rejetées et comptées.
class Decoder {
public:
    void feed(const uint8_t* data, size_t len);
    std::optional<Frame> next();
    uint32_t rejectedCount() const { return rejected_; }

private:
    std::vector<uint8_t> buffer_;
    uint32_t rejected_ = 0;
};

// Conversion Command <-> Frame et Frame -> RobotState / statut / obstacles.
Frame fromCommand(const Command& cmd, uint8_t seq);
bool toRobotState(const Frame& frame, RobotState& out);
bool toCommandStatus(const Frame& frame, uint32_t& cmd_id, CommandStatus& status);
bool toLidarScan(const Frame& frame, LidarScan& out);

}  // namespace ens::protocol
