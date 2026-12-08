#include "strategy.hpp"

namespace ens {

const char* toString(Phase phase) {
    switch (phase) {
        case Phase::Init: return "INIT";
        case Phase::WaitStart: return "WAIT_START";
        case Phase::Build: return "BUILD";
        case Phase::Attack: return "ATTACK";
        case Phase::Return: return "RETURN";
        case Phase::End: return "END";
        case Phase::Safe: return "SAFE";
    }
    return "?";
}

FsmDecisionMaker::FsmDecisionMaker(const Config& cfg, LogLevel level)
    : cfg_(cfg), logger_("strategy", level) {}

Result FsmDecisionMaker::loadPlan(const std::string& path) {
    // TODO(2 févr) : lire plan_default.yaml dans build_plan_ / attack_plan_.
    (void)path;
    return Result::Ok;
}

void FsmDecisionMaker::tick(TaskContext& ctx) {
    // TODO(2 févr) : snapshot, updatePhase, tick de current_, pickNextTask si fini.
    (void)ctx;
}

void FsmDecisionMaker::enterSafeMode(TaskContext& ctx) {
    // TODO(2 févr) : abort current_, Stop, phase Safe.
    (void)ctx;
}

void FsmDecisionMaker::setPhase(Phase next) {
    if (next == phase_) return;
    Phase old = phase_;
    phase_ = next;
    PHASE_CHANGED.emit(old, next);
}

void FsmDecisionMaker::updatePhase(const WorldSnapshot& world) {
    // TODO(2 févr) :
    //   WaitStart -> Build quand match_time_s >= 0
    //   Build -> Attack à attack_phase_start_s
    //   * -> Return quand temps restant < return_margin_s + temps de trajet estimé
    //   * -> End à duration_s
    (void)world;
}

void FsmDecisionMaker::pickNextTask(TaskContext& ctx, const WorldSnapshot& world) {
    // TODO(2 févr) : première tâche du plan dont canStart est vrai.
    (void)ctx;
    (void)world;
}

}  // namespace ens
