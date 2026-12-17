#pragma once
// Miroir typé de config.yaml. Chargé une fois, puis passé en const& partout.

#include <map>
#include <string>
#include <vector>

#include "utils.hpp"

namespace ens {

struct LogConfig {
    std::string global_level = "INFO";
    bool file = true;
    std::string dir = "logs";
    std::map<std::string, std::string> levels;
};

struct MainLoopConfig { double rate_hz = 20; };
struct WatchdogConfig { double check_period_s = 0.5; double max_silence_s = 1.0; };

struct RobotLinkConfig {
    std::string base_port, actuator_port;
    int baudrate = 115200;
    int heartbeat_period_ms = 100, link_timeout_ms = 300, command_timeout_ms = 500, max_retries = 3;
};

struct VisionLinkConfig { int listen_port = 5005; int max_packet_age_ms = 200; int lost_after_ms = 1000; };
struct LidarConfig { std::string port; int baudrate = 115200; int lost_after_ms = 300; };

struct TableConfig {
    double x_min_mm = -1500, x_max_mm = 1500, y_min_mm = -1000, y_max_mm = 1000;
    std::string zones_path;
};

struct ArucoConfig { std::vector<int> table_ids, our_ids, opponent_ids; int stone_id = 13; };
struct MatchConfig { double duration_s = 100, attack_phase_start_s = 85, return_margin_s = 10; };
struct RobotConfig { double radius_mm = 200; int max_stones_carried = 3; double v_max_mm_s = 500, w_max_rad_s = 3; };
struct WorldConfig { double object_stale_s = 2, stone_association_mm = 80, vision_weight = 0.2; };

struct NavConfig {
    double grid_resolution_mm = 20, inflation_mm = 50, opponent_radius_mm = 250;
    double lookahead_s = 1.0, replan_period_s = 0.5;
};

struct SafetyConfig { double stop_distance_mm = 150, slow_distance_mm = 350, table_margin_mm = 30; };

struct TasksConfig {
    double goto_tolerance_mm = 15, goto_tolerance_rad = 0.05, default_timeout_s = 8;
    int max_retries = 2;
};

struct StrategyConfig { std::string plan_path; };
struct ScoreConfig { std::map<std::string, int> points; };
struct RecorderConfig { bool enabled = true; std::string dir = "logs"; };

struct Config {
    LogConfig log;
    MainLoopConfig main_loop;
    WatchdogConfig watchdog;
    RobotLinkConfig robot_link;
    VisionLinkConfig vision_link;
    LidarConfig lidar;
    TableConfig table;
    ArucoConfig aruco;
    MatchConfig match;
    RobotConfig robot;
    WorldConfig world;
    NavConfig nav;
    SafetyConfig safety;
    TasksConfig tasks;
    StrategyConfig strategy;
    ScoreConfig score;
    RecorderConfig recorder;

    // Lit le YAML. Result::Error si fichier absent ou clé manquante (message explicite).
    static Result load(const std::string& path, Config& out);

    LogLevel levelFor(const std::string& module) const;
};

}  // namespace ens
