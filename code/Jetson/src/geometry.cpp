#include "geometry.hpp"

#include <algorithm>
#include <cmath>

namespace ens {

double normalizeAngle(double angle_rad) {
    while (angle_rad > M_PI) angle_rad -= 2 * M_PI;
    while (angle_rad < -M_PI) angle_rad += 2 * M_PI;
    return angle_rad;
}

double distance(const Vec2& a, const Vec2& b) {
    double dx = a.x_mm - b.x_mm;
    double dy = a.y_mm - b.y_mm;
    return std::hypot(dx, dy);
}

double distance(const Pose2D& a, const Pose2D& b) {
    return std::hypot(b.x_mm - a.x_mm, b.y_mm - a.y_mm);
}

double angleTo(const Pose2D& from, const Vec2& target) {
    double direction = std::atan2(target.y_mm - from.y_mm, target.x_mm - from.x_mm);
    return normalizeAngle(direction - from.theta_rad);
}

Vec2 toWorld(const Pose2D& frame, const Vec2& local) {
    double c = std::cos(frame.theta_rad), s = std::sin(frame.theta_rad);
    Vec2 world;
    world.x_mm = frame.x_mm + c * local.x_mm - s * local.y_mm;
    world.y_mm = frame.y_mm + s * local.x_mm + c * local.y_mm;
    return world;
}

Vec2 toLocal(const Pose2D& frame, const Vec2& world) {
    double dx = world.x_mm - frame.x_mm, dy = world.y_mm - frame.y_mm;
    double c = std::cos(frame.theta_rad), s = std::sin(frame.theta_rad);
    Vec2 local;
    local.x_mm =  c * dx + s * dy;
    local.y_mm = -s * dx + c * dy;
    return local;
}

double distancePointSegment(const Vec2& p, const Vec2& a, const Vec2& b) {
    double abx = b.x_mm - a.x_mm, aby = b.y_mm - a.y_mm;
    double len2 = abx * abx + aby * aby;
    if (len2 == 0) return distance(p, a);
    double t = ((p.x_mm - a.x_mm) * abx + (p.y_mm - a.y_mm) * aby) / len2;
    t = std::max(0.0, std::min(1.0, t));
    Vec2 proj{a.x_mm + t * abx, a.y_mm + t * aby};
    return distance(p, proj);
}

bool Rect::contains(const Vec2& p) const {
    return p.x_mm >= min.x_mm && p.x_mm <= max.x_mm &&
           p.y_mm >= min.y_mm && p.y_mm <= max.y_mm;
}

bool Circle::contains(const Vec2& p) const {
    return distance(center, p) <= radius_mm;
}

}  // namespace ens