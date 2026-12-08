#include "sim_vision.hpp"

namespace ens {

SimVision::SimVision(const Config& cfg, const SimLink& sim, LogLevel level)
    : cfg_(cfg), sim_(sim), logger_("sim_vision", level) {}
SimVision::~SimVision() { stop(); }

Result SimVision::start() { return Result::Ok; /* TODO(16 févr) */ }
void SimVision::stop() { /* TODO(16 févr) */ }

std::optional<VisionFrame> SimVision::latest() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return latest_;
}

bool SimVision::isLost() const { return false; /* TODO(16 févr) */ }
void SimVision::setDropRate(double rate) { drop_rate_ = rate; }
void SimVision::setNoiseMm(double sigma_mm) { noise_mm_ = sigma_mm; }

void SimVision::loop() {
    // TODO(16 févr) : à ~12 Hz, lire sim_.truePose(), ajouter bruit, perdre drop_rate_ des trames.
}

}  // namespace ens
