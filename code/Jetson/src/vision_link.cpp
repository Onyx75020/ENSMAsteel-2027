#include "vision_link.hpp"

namespace ens {

VisionLink::VisionLink(const VisionLinkConfig& cfg, const ArucoConfig& aruco, LogLevel level,
                       ThreadWatchdog& watchdog)
    : cfg_(cfg), aruco_(aruco), logger_("vision_link", level), watchdog_(watchdog) {}

VisionLink::~VisionLink() { stop(); }

Result VisionLink::start() {
    // TODO(22 déc) : ouvrir le socket UDP, lancer receiveLoop.
    return Result::Error;
}

void VisionLink::stop() {
    // TODO(22 déc)
}

std::optional<VisionFrame> VisionLink::latest() const {
    // TODO(22 déc) : nullopt si plus vieux que max_packet_age_ms.
    std::lock_guard<std::mutex> lock(mutex_);
    return latest_;
}

bool VisionLink::isLost() const {
    // TODO(22 déc) : rien reçu depuis lost_after_ms.
    return true;
}

void VisionLink::receiveLoop() {
    // TODO(22 déc) : recvfrom avec timeout, parsePacket, jeter frame_id <= last_frame_id_,
    // signaux VISION_LOST / VISION_BACK, watchdog_.heartbeat.
}

bool VisionLink::parsePacket(const std::string& json, VisionFrame& out) {
    // TODO(22 déc) : choisir une lib JSON (nlohmann/json) ou un format binaire simple.
    (void)json;
    (void)out;
    return false;
}

TimeMs VisionLink::toJetsonClock(double t_capture_mast_s) const {
    // TODO(22 déc)
    (void)t_capture_mast_s;
    return 0;
}

}  // namespace ens
