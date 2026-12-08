#pragma once
// Navigation : trajet + évitement. Interface remplaçable (V1 : grille + A*).

#include <optional>
#include <vector>

#include "config.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "world.hpp"

namespace ens {

using Path = std::vector<Vec2>;

class OccupancyGrid {
public:
    OccupancyGrid(const TableConfig& table, double resolution_mm);

    void clear();
    void addStatic(const Zones& zones, const NavConfig& cfg);          // remparts, carrières
    void addConstructions(const WorldSnapshot& world, const NavConfig& cfg);
    void addOpponent(const Pose2D& now, const Pose2D& predicted, double radius_mm);
    bool isFree(const Vec2& p) const;

private:
    int cols_ = 0, rows_ = 0;
    double resolution_mm_;
    TableConfig table_;
    std::vector<uint8_t> cells_;
};

class Navigator {
public:
    virtual ~Navigator() = default;
    virtual std::optional<Path> plan(const WorldSnapshot& world, const Pose2D& goal) = 0;
    virtual Pose2D nextWaypoint(const WorldSnapshot& world) = 0;
    virtual bool isPathBlocked(const WorldSnapshot& world) const = 0;
};

class AStarNavigator : public Navigator {  // V1
public:
    AStarNavigator(const Config& cfg, const World& world, LogLevel level);

    std::optional<Path> plan(const WorldSnapshot& world, const Pose2D& goal) override;
    Pose2D nextWaypoint(const WorldSnapshot& world) override;
    bool isPathBlocked(const WorldSnapshot& world) const override;

private:
    std::optional<Path> aStar(const Vec2& start, const Vec2& goal) const;
    Path smooth(const Path& raw) const;

    const Config& cfg_;
    const World& world_;
    Logger logger_;
    OccupancyGrid grid_;
    Path current_path_;
    Pose2D current_goal_;
};

}  // namespace ens
