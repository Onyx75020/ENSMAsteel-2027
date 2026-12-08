#include "world.hpp"

namespace ens {

Result Zones::load(const std::string& path, Zones& out) {
    // TODO(5 janv) : lire zones.yaml (recopier le plan officiel 2027).
    (void)path;
    (void)out;
    return Result::Ok;
}

// ----- ComplementaryLocalizer
ComplementaryLocalizer::ComplementaryLocalizer(const WorldConfig& cfg) : cfg_(cfg) {}

void ComplementaryLocalizer::predict(const Pose2D& odom_pose, TimeMs t_ms) {
    // TODO(5 janv) : estimate_ = odom_pose corrigée par offset_.
    (void)odom_pose;
    (void)t_ms;
}

void ComplementaryLocalizer::correct(const Pose2D& vision_pose, TimeMs t_capture_ms) {
    // TODO(5 janv) : rapprocher offset_ de l'écart vision/odométrie avec vision_weight.
    // Attention : comparer à l'estimation AU MOMENT t_capture_ms, pas maintenant.
    (void)vision_pose;
    (void)t_capture_ms;
}

Pose2D ComplementaryLocalizer::estimate() const { return estimate_; }

// ----- ConstantVelocityPredictor
Pose2D ConstantVelocityPredictor::predict(const OpponentState& now, double horizon_s) const {
    // TODO(5 janv)
    (void)horizon_s;
    return now.pose;
}

// ----- World
World::World(const Config& cfg, Zones zones, std::unique_ptr<Localizer> localizer,
             std::unique_ptr<OpponentPredictor> predictor, LogLevel level)
    : cfg_(cfg),
      zones_(std::move(zones)),
      localizer_(std::move(localizer)),
      predictor_(std::move(predictor)),
      logger_("world", level) {}

void World::updateFromRobot(const RobotState& state) {
    // TODO(5 janv) : localizer_->predict, match_time_s, stones_carried d'après vacuum_ok.
    (void)state;
}

void World::updateFromVision(const VisionFrame& frame) {
    // TODO(5 janv) : notre robot -> localizer_->correct ; adversaire ; pierres.
    (void)frame;
}

void World::updateFromLidar(const LidarScan& scan) {
    // TODO(5 janv) : lidar_ok, éventuellement aide au suivi de l'adversaire.
    (void)scan;
}

void World::setVisionOk(bool ok) {
    std::lock_guard<std::mutex> lock(mutex_);
    state_.vision_ok = ok;
}

void World::markStoneCarried(int track_id) { (void)track_id; /* TODO(19 janv) */ }
void World::markStonePlaced(int track_id, BuildType type, int zone_index) {
    // TODO(26 janv)
    (void)track_id;
    (void)type;
    (void)zone_index;
}

WorldSnapshot World::snapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return state_;
}

void World::trackStones(const std::vector<Detection>& stones, TimeMs t_ms) {
    // TODO(5 janv) : associer chaque détection à la pierre suivie la plus proche
    // (< stone_association_mm), sinon nouvelle piste.
    (void)stones;
    (void)t_ms;
}

void World::updateOpponent(const Detection& det, TimeMs t_ms) {
    // TODO(5 janv) : position + vitesse filtrée.
    (void)det;
    (void)t_ms;
}

void World::dropStaleObjects(TimeMs now_ms) {
    // TODO(5 janv) : oublier ce qui n'a pas été vu depuis object_stale_s (sauf pierres en carrière).
    (void)now_ms;
}

}  // namespace ens
