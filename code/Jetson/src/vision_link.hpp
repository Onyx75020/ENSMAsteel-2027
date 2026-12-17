#pragma once
// Reçoit les détections envoyées par le RPi du mât (UDP, JSON). Ne reçoit jamais de vidéo.

#include <atomic>
#include <mutex>
#include <optional>
#include <thread>

#include "config.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "watchdog.hpp"

namespace ens {

class VisionSource {
public:
    virtual ~VisionSource() = default;
    virtual Result start() = 0;
    virtual void stop() = 0;
    // Dernière trame valide et assez récente, sinon nullopt.
    virtual std::optional<VisionFrame> latest() const = 0;
    virtual bool isLost() const = 0;

    Signal<> VISION_LOST;
    Signal<> VISION_BACK;
};

class VisionLink : public VisionSource {
public:
    VisionLink(const VisionLinkConfig& cfg, const ArucoConfig& aruco, LogLevel level,
               ThreadWatchdog& watchdog);
    ~VisionLink() override;

    Result start() override;
    void stop() override;
    std::optional<VisionFrame> latest() const override;
    bool isLost() const override;

private:
    void receiveLoop();                                      // thread UDP
    bool parsePacket(const std::string& json, VisionFrame& out);
    TimeMs toJetsonClock(double t_capture_mast_s) const;     // horloges synchronisées (chrony)

    VisionLinkConfig cfg_;
    ArucoConfig aruco_;
    Logger logger_;
    ThreadWatchdog& watchdog_;

    int socket_fd_ = -1;
    std::thread thread_;
    std::atomic<bool> running_{false};

    mutable std::mutex mutex_;
    std::optional<VisionFrame> latest_;
    uint32_t last_frame_id_ = 0;
};

}  // namespace ens
