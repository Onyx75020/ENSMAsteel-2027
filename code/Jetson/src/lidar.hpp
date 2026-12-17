#pragma once
// Lit les obstacles déjà filtrés par la carte filtre LiDAR (USB série).

#include <atomic>
#include <mutex>
#include <optional>
#include <thread>

#include "config.hpp"
#include "protocol.hpp"
#include "serial_port.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "watchdog.hpp"

namespace ens {

class LidarSource {
public:
    virtual ~LidarSource() = default;
    virtual Result start() = 0;
    virtual void stop() = 0;
    virtual std::optional<LidarScan> latest() const = 0;
    virtual bool isLost() const = 0;

    Signal<> LIDAR_LOST;
};

class Lidar : public LidarSource {
public:
    Lidar(const LidarConfig& cfg, LogLevel level, ThreadWatchdog& watchdog);
    ~Lidar() override;

    Result start() override;
    void stop() override;
    std::optional<LidarScan> latest() const override;
    bool isLost() const override;

    // Obstacle le plus proche dans un cône devant/derrière le robot (utilisé par safety).
    std::optional<Obstacle> closestInCone(double center_rad, double half_width_rad) const;

private:
    void readerLoop();

    LidarConfig cfg_;
    Logger logger_;
    ThreadWatchdog& watchdog_;
    SerialPort serial_;
    protocol::Decoder decoder_;
    std::thread thread_;
    std::atomic<bool> running_{false};

    mutable std::mutex mutex_;
    std::optional<LidarScan> latest_;
};

}  // namespace ens
