#pragma once
// L'état du monde unique. Écrit par la boucle principale, lu via snapshot() (copie).
// Contient deux interfaces remplaçables : Localizer et OpponentPredictor.

#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "config.hpp"
#include "types.hpp"
#include "utils.hpp"

namespace ens {

// ----- Géométrie du plateau (zones.yaml)
struct Zones {
    std::vector<Rect> throne_rooms, castle_courtyards, walls, moats;
    std::vector<Circle> towers;
    std::vector<Vec2> quarries;
    static Result load(const std::string& path, Zones& out);
};

// ----- Objets suivis
enum class StoneState { Standing, Lying, Carried, Placed };

struct TrackedStone {
    int track_id = -1;            // tous les tags valent 13 : on suit par position
    Vec2 position;
    StoneState state = StoneState::Standing;
    TimeMs last_seen_ms = 0;
};

struct OpponentState {
    Pose2D pose;
    Vec2 velocity_mm_s;
    TimeMs last_seen_ms = 0;
    bool visible = false;
};

enum class BuildType { Wall, Tower, Gate };
struct Construction { BuildType type; int zone_index = -1; int stones = 0; bool ours = true; };

struct WorldSnapshot {
    TimeMs t_ms = 0;
    Pose2D robot_pose;            // fusionnée
    bool robot_pose_valid = false;
    double match_time_s = -1;
    std::optional<OpponentState> opponent;
    std::vector<TrackedStone> stones;
    std::vector<Construction> constructions;
    int stones_carried = 0;
    bool graal_carried = false;
    bool vision_ok = false;
    bool lidar_ok = false;
};

// ----- Interfaces remplaçables
class Localizer {
public:
    virtual ~Localizer() = default;
    virtual void predict(const Pose2D& odom_pose, TimeMs t_ms) = 0;   // odométrie, haute fréquence
    virtual void correct(const Pose2D& vision_pose, TimeMs t_capture_ms) = 0;  // recalage mât
    virtual Pose2D estimate() const = 0;
};

class ComplementaryLocalizer : public Localizer {  // V1
public:
    explicit ComplementaryLocalizer(const WorldConfig& cfg);
    void predict(const Pose2D& odom_pose, TimeMs t_ms) override;
    void correct(const Pose2D& vision_pose, TimeMs t_capture_ms) override;
    Pose2D estimate() const override;

private:
    WorldConfig cfg_;
    Pose2D estimate_;
    Pose2D offset_;  // écart odométrie -> table, corrigé par la vision
};

class OpponentPredictor {
public:
    virtual ~OpponentPredictor() = default;
    virtual Pose2D predict(const OpponentState& now, double horizon_s) const = 0;
};

class ConstantVelocityPredictor : public OpponentPredictor {  // V1
public:
    Pose2D predict(const OpponentState& now, double horizon_s) const override;
};

// ----- Le monde
class World {
public:
    World(const Config& cfg, Zones zones, std::unique_ptr<Localizer> localizer,
          std::unique_ptr<OpponentPredictor> predictor, LogLevel level);

    void updateFromRobot(const RobotState& state);
    void updateFromVision(const VisionFrame& frame);
    void updateFromLidar(const LidarScan& scan);
    void setVisionOk(bool ok);

    // Mises à jour décidées par les tâches (ex. une pierre a été posée).
    void markStoneCarried(int track_id);
    void markStonePlaced(int track_id, BuildType type, int zone_index);

    WorldSnapshot snapshot() const;
    const Zones& zones() const { return zones_; }
    const OpponentPredictor& predictor() const { return *predictor_; }

private:
    void trackStones(const std::vector<Detection>& stones, TimeMs t_ms);  // association au plus proche
    void updateOpponent(const Detection& det, TimeMs t_ms);
    void dropStaleObjects(TimeMs now_ms);

    const Config& cfg_;
    Zones zones_;
    std::unique_ptr<Localizer> localizer_;
    std::unique_ptr<OpponentPredictor> predictor_;
    Logger logger_;

    mutable std::mutex mutex_;
    WorldSnapshot state_;
    int next_track_id_ = 0;
};

}  // namespace ens
