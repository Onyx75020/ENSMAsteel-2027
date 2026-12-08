#include "lidar.hpp"

namespace ens {

Lidar::Lidar(const LidarConfig& cfg, LogLevel level, ThreadWatchdog& watchdog)
    : cfg_(cfg), logger_("lidar", level), watchdog_(watchdog) {}

Lidar::~Lidar() { stop(); }

Result Lidar::start() {
    // TODO(29 déc) : ouvrir le port, lancer readerLoop, enregistrer au watchdog.
    return Result::Error;
}

void Lidar::stop() {
    // TODO(29 déc)
}

std::optional<LidarScan> Lidar::latest() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return latest_;
}

bool Lidar::isLost() const {
    // TODO(29 déc) : rien reçu depuis lost_after_ms.
    return true;
}

std::optional<Obstacle> Lidar::closestInCone(double center_rad, double half_width_rad) const {
    // TODO(29 déc)
    (void)center_rad;
    (void)half_width_rad;
    return std::nullopt;
}

void Lidar::readerLoop() {
    // TODO(29 déc) : read -> decoder -> protocol::toLidarScan -> latest_, watchdog_.heartbeat.
}

}  // namespace ens
