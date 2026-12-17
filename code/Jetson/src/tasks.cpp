#include "tasks.hpp"

#include "watchdog.hpp"

namespace ens {

uint32_t TaskContext::send(const Command& cmd, const WorldSnapshot& snap) {
    // TODO(19 janv) : safety.check -> si autorisé link.sendCommand, sinon log + 0.
    (void)cmd;
    (void)snap;
    return 0;
}

// ----- Task (base)
Task::Task(std::string name, double timeout_s) : name_(std::move(name)), timeout_s_(timeout_s) {}

Result Task::start(TaskContext& ctx) {
    // TODO(19 janv) : vérifier canStart, start_ms_ = nowMs(), status_ = Running, onStart.
    (void)ctx;
    return Result::Rejected;
}

TaskStatus Task::tick(TaskContext& ctx) {
    // TODO(19 janv) : timeout -> retry ou Failed ; sinon status_ = onTick(ctx).
    (void)ctx;
    return status_;
}

void Task::abort(TaskContext& ctx) {
    onAbort(ctx);
    status_ = TaskStatus::Aborted;
}

void Task::onAbort(TaskContext& ctx) {
    // Par défaut : arrêter le robot.
    (void)ctx;
}

// ----- GotoTask
GotoTask::GotoTask(Pose2D goal, double timeout_s) : Task("goto", timeout_s), goal_(goal) {}
bool GotoTask::canStart(const WorldSnapshot& world) const { return world.robot_pose_valid; }
void GotoTask::onStart(TaskContext& ctx) { (void)ctx; /* TODO(19 janv) : nav.plan */ }
TaskStatus GotoTask::onTick(TaskContext& ctx) {
    // TODO(19 janv) : Planning -> Moving (waypoints, replanif si bloqué) -> Arrived (tolérances).
    (void)ctx;
    return TaskStatus::Running;
}

// ----- PickStoneTask
PickStoneTask::PickStoneTask(int id, double t) : Task("pick_stone", t), stone_track_id_(id) {}
bool PickStoneTask::canStart(const WorldSnapshot& w) const { (void)w; return false; /* TODO(19 janv) */ }
void PickStoneTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus PickStoneTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(19 janv) */ }

// ----- BuildTowerTask
BuildTowerTask::BuildTowerTask(int z, double t) : Task("build_tower", t), tower_zone_(z) {}
bool BuildTowerTask::canStart(const WorldSnapshot& w) const { (void)w; return false; /* TODO(26 janv) */ }
void BuildTowerTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus BuildTowerTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(26 janv) */ }

// ----- BuildWallTask
BuildWallTask::BuildWallTask(int z, double t) : Task("build_wall", t), wall_zone_(z) {}
bool BuildWallTask::canStart(const WorldSnapshot& w) const { (void)w; return false; /* TODO(26 janv) */ }
void BuildWallTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus BuildWallTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(26 janv) */ }

// ----- StoreCourtyardTask
StoreCourtyardTask::StoreCourtyardTask(double t) : Task("store_courtyard", t) {}
bool StoreCourtyardTask::canStart(const WorldSnapshot& w) const { (void)w; return false; /* TODO(26 janv) */ }
void StoreCourtyardTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus StoreCourtyardTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(26 janv) */ }

// ----- PlaceGraalTask
PlaceGraalTask::PlaceGraalTask(int level, double t) : Task("place_graal", t), level_(level) {}
bool PlaceGraalTask::canStart(const WorldSnapshot& w) const { (void)w; return false; /* TODO(26 janv) */ }
void PlaceGraalTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus PlaceGraalTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(26 janv) */ }

// ----- LaunchBallsTask
LaunchBallsTask::LaunchBallsTask(double t) : Task("launch_balls", t) {}
bool LaunchBallsTask::canStart(const WorldSnapshot& w) const { (void)w; return false; /* TODO(26 janv) : match_time >= 85 s */ }
void LaunchBallsTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus LaunchBallsTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(26 janv) */ }

// ----- ReturnThroneTask
ReturnThroneTask::ReturnThroneTask(double t) : Task("return_throne", t) {}
bool ReturnThroneTask::canStart(const WorldSnapshot& w) const { return w.robot_pose_valid; }
void ReturnThroneTask::onStart(TaskContext& ctx) { (void)ctx; }
TaskStatus ReturnThroneTask::onTick(TaskContext& ctx) { (void)ctx; return TaskStatus::Running; /* TODO(26 janv) */ }

std::unique_ptr<Task> makeTask(const std::string& spec, const Config& cfg) {
    // TODO(2 févr) : parser "build_tower 2", "pick_stone nearest", etc.
    (void)spec;
    (void)cfg;
    return nullptr;
}

}  // namespace ens
