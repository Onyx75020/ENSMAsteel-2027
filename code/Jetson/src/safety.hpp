#pragma once
// Bouclier de sécurité : dernier filtre avant robot_link. Jamais remplacé par un modèle.

#include "config.hpp"
#include "lidar.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "world.hpp"

namespace ens {

struct SafetyVerdict {
    bool allowed = false;
    Command command;          // éventuellement modifiée (vitesse réduite)
    std::string reason;       // pour les logs
};

class SafetyShield {
public:
    SafetyShield(const Config& cfg, const LidarSource& lidar, LogLevel level);

    // Vérifie un ordre de déplacement avant envoi. Les ordres d'actionneurs passent sans filtre.
    SafetyVerdict check(const Command& cmd, const WorldSnapshot& world) const;

private:
    bool insideTable(const Vec2& target) const;
    bool obstacleInDirection(const Pose2D& robot, const Vec2& target, double& distance_mm) const;

    const Config& cfg_;
    const LidarSource& lidar_;
    Logger logger_;
};

}  // namespace ens
