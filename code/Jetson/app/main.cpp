// Assemble les objets et cadence la boucle principale. Ne décide rien.
//
// Usage : ensmasteel <config.yaml> [--sim]

#include <chrono>
#include <csignal>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

#include "config.hpp"
#include "lidar.hpp"
#include "nav.hpp"
#include "recorder.hpp"
#include "robot_link.hpp"
#include "safety.hpp"
#include "sim_link.hpp"
#include "sim_vision.hpp"
#include "strategy.hpp"
#include "vision_link.hpp"
#include "watchdog.hpp"
#include "world.hpp"

namespace {
volatile std::sig_atomic_t g_stop = 0;
void onSignal(int) { g_stop = 1; }
}  // namespace

int main(int argc, char** argv) {
    using namespace ens;

    const std::string config_path = argc > 1 ? argv[1] : "config/config.yaml";
    const bool sim = argc > 2 && std::string(argv[2]) == "--sim";

    Config cfg;
    if (Config::load(config_path, cfg) != Result::Ok) {
        std::cerr << "config invalide : " << config_path << "\n";
        return 1;
    }
    if (cfg.log.file) Logger::openFile(cfg.log.dir);
    Logger logger("main", cfg.levelFor("main"));
    logger.info("test");

    std::signal(SIGINT, onSignal);
    std::signal(SIGTERM, onSignal);

    // ----- Briques
    ThreadWatchdog watchdog(cfg.watchdog);

    std::unique_ptr<RobotLink> link;
    std::unique_ptr<VisionSource> vision;
    SimLink* sim_link = nullptr;
    if (sim) {
        auto s = std::make_unique<SimLink>(cfg, cfg.levelFor("sim"));
        sim_link = s.get();
        vision = std::make_unique<SimVision>(cfg, *s, cfg.levelFor("sim"));
        link = std::move(s);
    } else {
        link = std::make_unique<SerialLink>(cfg.robot_link, cfg.levelFor("robot_link"), watchdog);
        vision = std::make_unique<VisionLink>(cfg.vision_link, cfg.aruco, cfg.levelFor("vision_link"), watchdog);
    }
    (void)sim_link;

    Lidar lidar(cfg.lidar, cfg.levelFor("lidar"), watchdog);  // TODO(16 févr) : SimLidar en mode --sim

    Zones zones;
    Zones::load(cfg.table.zones_path, zones);
    World world(cfg, zones, std::make_unique<ComplementaryLocalizer>(cfg.world),
                std::make_unique<ConstantVelocityPredictor>(), cfg.levelFor("world"));

    AStarNavigator nav(cfg, world, cfg.levelFor("nav"));
    SafetyShield safety(cfg, lidar, cfg.levelFor("safety"));
    FsmDecisionMaker strategy(cfg, cfg.levelFor("strategy"));
    Recorder recorder(cfg.recorder, cfg.levelFor("recorder"));

    Logger task_logger("tasks", cfg.levelFor("tasks"));
    TaskContext ctx{cfg, world, *link, nav, safety, task_logger};

    // ----- Signaux
    link->CONNECTION_LOST.connect([&] { strategy.enterSafeMode(ctx); });
    vision->VISION_LOST.connect([&] { world.setVisionOk(false); });
    vision->VISION_BACK.connect([&] { world.setVisionOk(true); });
    watchdog.THREAD_DEAD.connect([&](const std::string& name) {
        logger.error("thread mort : " + name);
        strategy.enterSafeMode(ctx);
    });
    strategy.PHASE_CHANGED.connect([&](Phase from, Phase to) {
        logger.info(std::string("phase ") + toString(from) + " -> " + toString(to));
    });

    // ----- Démarrage
    if (strategy.loadPlan(cfg.strategy.plan_path) != Result::Ok) return 1;
    link->connect();
    vision->start();
    lidar.start();
    watchdog.start();
    if (cfg.recorder.enabled) recorder.start();

    // ----- Boucle principale
    const auto period = std::chrono::duration<double>(1.0 / cfg.main_loop.rate_hz);
    auto next = std::chrono::steady_clock::now();
    while (!g_stop) {
        world.updateFromRobot(link->state());
        if (auto frame = vision->latest()) world.updateFromVision(*frame);
        if (auto scan = lidar.latest()) world.updateFromLidar(*scan);

        strategy.tick(ctx);

        CycleRecord rec;
        rec.t_ms = nowMs();
        rec.world = world.snapshot();
        rec.phase = strategy.phase();
        recorder.record(std::move(rec));

        if (strategy.phase() == Phase::End) break;

        next += std::chrono::duration_cast<std::chrono::steady_clock::duration>(period);
        std::this_thread::sleep_until(next);
        // TODO(2 févr) : logger un warning si un cycle dépasse sa période.
    }

    // ----- Arrêt propre
    strategy.enterSafeMode(ctx);
    recorder.stop();
    watchdog.stop();
    lidar.stop();
    vision->stop();
    link->disconnect();
    Logger::closeFile();
    return 0;
}
