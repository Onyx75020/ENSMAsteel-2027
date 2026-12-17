#pragma once
// Données échangées entre modules. Pas de logique ici.

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "geometry.hpp"

namespace ens {

using TimeMs = int64_t;  // horloge monotone du Jetson

// ----- Vision (mât -> Jetson)
enum class DetectionKind { OurRobot, Opponent, Stone };

struct Detection {
    DetectionKind kind;
    int aruco_id = -1;
    Pose2D pose;
    double confidence = 0;
};

struct VisionFrame {
    uint32_t frame_id = 0;
    TimeMs t_capture_ms = 0;  // déjà converti dans l'horloge du Jetson
    bool mapping_ok = false;
    std::vector<Detection> detections;
};

// ----- LiDAR (carte filtre -> Jetson)
struct Obstacle {
    double angle_rad = 0;     // repère robot
    double distance_mm = 0;
};

struct LidarScan {
    TimeMs t_ms = 0;
    std::vector<Obstacle> obstacles;
};

// ----- Cartes (robot_link)
enum class CommandType {
    // carte base
    Goto, GotoFwd, Move, Rotate, SetSpeed, SetPose, Stop,
    // carte actionneurs mère
    Grab, Release, Lift, Tilt, GraalTake, GraalPlace, Launch, Home,
    // interne
    Heartbeat
};

enum class Board { Base, ActuatorMother };

struct Command {
    uint32_t id = 0;  // attribué par RobotLink
    Board board = Board::Base;
    CommandType type = CommandType::Stop;
    std::vector<double> args;  // ex. Goto : x_mm, y_mm, theta_rad
};

enum class CommandStatus { Unknown, Accepted, Running, Done, Failed, Timeout };

struct RobotState {
    TimeMs t_ms = 0;
    Pose2D odom_pose;            // odométrie OTOS + IMU
    double match_time_s = -1;    // -1 = match pas lancé (chrono tenu par la carte base)
    bool emergency_stop = false;
    std::vector<bool> vacuum_ok; // un par paire de ventouses
};

}  // namespace ens
