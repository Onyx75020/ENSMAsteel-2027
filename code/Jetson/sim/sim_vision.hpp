#pragma once
// Fausse vision du mât : génère des VisionFrame à partir de la simu, avec bruit et pertes.

#include <atomic>
#include <mutex>
#include <thread>

#include "sim_link.hpp"
#include "vision_link.hpp"

namespace ens {

class SimVision : public VisionSource {
public:
    SimVision(const Config& cfg, const SimLink& sim, LogLevel level);
    ~SimVision() override;

    Result start() override;
    void stop() override;
    std::optional<VisionFrame> latest() const override;
    bool isLost() const override;

    void setDropRate(double rate);   // proportion de paquets perdus (test du mode dégradé)
    void setNoiseMm(double sigma_mm);

private:
    void loop();

    const Config& cfg_;
    const SimLink& sim_;
    Logger logger_;
    std::thread thread_;
    std::atomic<bool> running_{false};
    mutable std::mutex mutex_;
    std::optional<VisionFrame> latest_;
    double drop_rate_ = 0, noise_mm_ = 0;
};

}  // namespace ens
