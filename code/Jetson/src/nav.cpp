#include "nav.hpp"

namespace ens {

OccupancyGrid::OccupancyGrid(const TableConfig& table, double resolution_mm)
    : resolution_mm_(resolution_mm), table_(table) {
    // TODO(12 janv) : dimensionner cols_, rows_, cells_.
}

void OccupancyGrid::clear() { /* TODO(12 janv) */ }
void OccupancyGrid::addStatic(const Zones&, const NavConfig&) { /* TODO(12 janv) */ }
void OccupancyGrid::addConstructions(const WorldSnapshot&, const NavConfig&) { /* TODO(12 janv) */ }
void OccupancyGrid::addOpponent(const Pose2D&, const Pose2D&, double) { /* TODO(12 janv) */ }
bool OccupancyGrid::isFree(const Vec2&) const { return true; /* TODO(12 janv) */ }

AStarNavigator::AStarNavigator(const Config& cfg, const World& world, LogLevel level)
    : cfg_(cfg), world_(world), logger_("nav", level), grid_(cfg.table, cfg.nav.grid_resolution_mm) {}

std::optional<Path> AStarNavigator::plan(const WorldSnapshot& world, const Pose2D& goal) {
    // TODO(12 janv) : reconstruire la grille, aStar, smooth, garder current_path_.
    (void)world;
    (void)goal;
    return std::nullopt;
}

Pose2D AStarNavigator::nextWaypoint(const WorldSnapshot& world) {
    // TODO(12 janv)
    (void)world;
    return current_goal_;
}

bool AStarNavigator::isPathBlocked(const WorldSnapshot& world) const {
    // TODO(12 janv) : le chemin restant traverse-t-il l'adversaire prédit ?
    (void)world;
    return false;
}

std::optional<Path> AStarNavigator::aStar(const Vec2&, const Vec2&) const { return std::nullopt; }
Path AStarNavigator::smooth(const Path& raw) const { return raw; }

}  // namespace ens
