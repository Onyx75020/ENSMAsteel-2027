#pragma once
// Géométrie 2D dans le repère table (centre, mm, rad).

namespace ens {

struct Vec2 {
    double x_mm = 0, y_mm = 0;
};

struct Pose2D {
    double x_mm = 0, y_mm = 0, theta_rad = 0;
};

double normalizeAngle(double angle_rad);                 // -> ]-pi, pi]
double distance(const Vec2& a, const Vec2& b);
double distance(const Pose2D& a, const Pose2D& b);
double angleTo(const Pose2D& from, const Vec2& target);  // cap relatif vers une cible
Vec2 toWorld(const Pose2D& frame, const Vec2& local);    // repère robot -> table
Vec2 toLocal(const Pose2D& frame, const Vec2& world);    // repère table -> robot
double distancePointSegment(const Vec2& p, const Vec2& a, const Vec2& b);

struct Rect { Vec2 min, max; bool contains(const Vec2& p) const; };
struct Circle { Vec2 center; double radius_mm = 0; bool contains(const Vec2& p) const; };

}  // namespace ens
