#include "recorder.hpp"

namespace ens {

Recorder::Recorder(const RecorderConfig& cfg, LogLevel level) : cfg_(cfg), logger_("recorder", level) {}
Recorder::~Recorder() { stop(); }

Result Recorder::start() {
    // TODO(9 févr)
    return Result::Ok;
}

void Recorder::stop() {
    // TODO(9 févr) : running_ = false, cv_.notify_all, join, close.
}

void Recorder::record(CycleRecord rec) {
    // TODO(9 févr) : push sous mutex + notify.
    (void)rec;
}

void Recorder::writerLoop() {
    // TODO(9 févr) : attendre sur cv_, vider la file, écrire une ligne JSON par cycle.
}

std::string Recorder::toJson(const CycleRecord& rec) const {
    // TODO(9 févr)
    (void)rec;
    return "{}";
}

}  // namespace ens
