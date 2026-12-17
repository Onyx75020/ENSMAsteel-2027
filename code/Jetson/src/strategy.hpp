#pragma once
// Décision : quelle tâche lancer ensuite. Interface remplaçable.
// V1 : machine à états des phases + plan YAML (déterministe).
// Plus tard : sélecteur par score, optimiseur (génétique / fourmis).

#include <deque>
#include <memory>
#include <string>

#include "tasks.hpp"

namespace ens {

enum class Phase { Init, WaitStart, Build, Attack, Return, End, Safe };
const char* toString(Phase phase);

class DecisionMaker {
public:
    virtual ~DecisionMaker() = default;
    virtual Result loadPlan(const std::string& path) = 0;
    virtual void tick(TaskContext& ctx) = 0;   // appelé à chaque cycle de la boucle principale
    virtual void enterSafeMode(TaskContext& ctx) = 0;
    virtual Phase phase() const = 0;

    Signal<Phase, Phase> PHASE_CHANGED;  // ancienne, nouvelle
};

class FsmDecisionMaker : public DecisionMaker {  // V1
public:
    FsmDecisionMaker(const Config& cfg, LogLevel level);

    Result loadPlan(const std::string& path) override;
    void tick(TaskContext& ctx) override;
    void enterSafeMode(TaskContext& ctx) override;
    Phase phase() const override { return phase_; }

private:
    void setPhase(Phase next);
    void updatePhase(const WorldSnapshot& world);  // tirette, 85 s, temps restant pour rentrer, 100 s
    void pickNextTask(TaskContext& ctx, const WorldSnapshot& world);

    const Config& cfg_;
    Logger logger_;
    Phase phase_ = Phase::Init;
    std::deque<std::string> build_plan_, attack_plan_;
    std::unique_ptr<Task> current_;
};

}  // namespace ens
