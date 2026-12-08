#pragma once
// Une action du match = une petite machine à états.
// Chaque tâche : préconditions (canStart), étapes (tick), vérification, timeout, retry.

#include <memory>
#include <string>

#include "config.hpp"
#include "nav.hpp"
#include "robot_link.hpp"
#include "safety.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "world.hpp"

namespace ens {

enum class TaskStatus { Pending, Running, Succeeded, Failed, Aborted };

// Tout ce dont une tâche a besoin, sans rien importer d'autre.
struct TaskContext {
    const Config& cfg;
    World& world;
    RobotLink& link;
    Navigator& nav;
    const SafetyShield& safety;
    Logger& logger;

    // Passe TOUJOURS par le bouclier. Retourne l'id de l'ordre, 0 si refusé.
    uint32_t send(const Command& cmd, const WorldSnapshot& snap);
};

class Task {
public:
    explicit Task(std::string name, double timeout_s);
    virtual ~Task() = default;

    virtual bool canStart(const WorldSnapshot& world) const = 0;
    Result start(TaskContext& ctx);
    TaskStatus tick(TaskContext& ctx);   // appelé à chaque cycle
    void abort(TaskContext& ctx);

    const std::string& name() const { return name_; }
    TaskStatus status() const { return status_; }

protected:
    virtual void onStart(TaskContext& ctx) = 0;
    virtual TaskStatus onTick(TaskContext& ctx) = 0;  // fait avancer les sous-états
    virtual void onAbort(TaskContext& ctx);

    std::string name_;
    double timeout_s_;
    TaskStatus status_ = TaskStatus::Pending;
    TimeMs start_ms_ = 0;
    int retries_ = 0;
};

// ----- Tâches 2027

class GotoTask : public Task {
public:
    GotoTask(Pose2D goal, double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
private:
    enum class Step { Planning, Moving, Arrived };
    Step step_ = Step::Planning;
    Pose2D goal_;
    uint32_t current_cmd_ = 0;
};

class PickStoneTask : public Task {          // carrière ou pierre couchée
public:
    PickStoneTask(int stone_track_id, double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
private:
    enum class Step { Approach, Align, Grab, Verify };   // Verify = capteurs de vide
    Step step_ = Step::Approach;
    int stone_track_id_;
};

class BuildTowerTask : public Task {         // 1 pierre debout dans un cercle
public:
    BuildTowerTask(int tower_zone, double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
private:
    int tower_zone_;
};

class BuildWallTask : public Task {          // 3 pierres couchées empilées
public:
    BuildWallTask(int wall_zone, double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
private:
    int wall_zone_;
};

class StoreCourtyardTask : public Task {     // max 3 pierres stockées dans la cour
public:
    explicit StoreCourtyardTask(double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
};

class PlaceGraalTask : public Task {         // le Graal ne sort jamais du château
public:
    PlaceGraalTask(int level, double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
private:
    int level_;
};

class LaunchBallsTask : public Task {        // seulement après 85 s
public:
    explicit LaunchBallsTask(double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
};

class ReturnThroneTask : public Task {       // fin de match, entièrement dans la zone
public:
    explicit ReturnThroneTask(double timeout_s);
    bool canStart(const WorldSnapshot& world) const override;
protected:
    void onStart(TaskContext& ctx) override;
    TaskStatus onTick(TaskContext& ctx) override;
};

// Fabrique à partir d'une ligne du plan YAML (ex. "build_tower 2").
std::unique_ptr<Task> makeTask(const std::string& spec, const Config& cfg);

}  // namespace ens
