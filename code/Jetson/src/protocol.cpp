#include "protocol.hpp"

namespace ens::protocol {

// TODO(24 nov) : tout le fichier + tests/test_protocol.cpp.

uint16_t crc16(const uint8_t*, size_t) { return 0; }

std::vector<uint8_t> encode(const Frame&) { return {}; }

void Decoder::feed(const uint8_t* data, size_t len) { buffer_.insert(buffer_.end(), data, data + len); }

std::optional<Frame> Decoder::next() {
    // TODO(24 nov) : chercher SYNC, vérifier LEN et CRC, extraire, sinon rejected_++.
    return std::nullopt;
}

Frame fromCommand(const Command& cmd, uint8_t seq) {
    Frame f;
    f.seq = seq;
    f.cmd_id = cmd.id;
    return f;
}

bool toRobotState(const Frame&, RobotState&) { return false; }
bool toCommandStatus(const Frame&, uint32_t&, CommandStatus&) { return false; }
bool toLidarScan(const Frame&, LidarScan&) { return false; }

}  // namespace ens::protocol
