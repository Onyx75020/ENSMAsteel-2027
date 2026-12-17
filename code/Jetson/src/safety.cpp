#include "safety.hpp"

namespace ens {

SafetyShield::SafetyShield(const Config& cfg, const LidarSource& lidar, LogLevel level)
    : cfg_(cfg), lidar_(lidar), logger_("safety", level) {}

SafetyVerdict SafetyShield::check(const Command& cmd, const WorldSnapshot& world) const {
    // TODO(29 déc) : cible hors table -> refus ; obstacle < stop_distance -> refus (Stop) ;
    // obstacle < slow_distance -> vitesse réduite ; LiDAR perdu -> refus.
    (void)world;
    SafetyVerdict v;
    v.allowed = false;
    v.command = cmd;
    v.reason = "not implemented";
    return v;
}

bool SafetyShield::insideTable(const Vec2&) const { return false; /* TODO(29 déc) */ }
bool SafetyShield::obstacleInDirection(const Pose2D&, const Vec2&, double&) const { return true; /* TODO(29 déc) */ }

}  // namespace ens
