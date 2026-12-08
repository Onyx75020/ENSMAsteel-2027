#include "config.hpp"

#include <yaml-cpp/yaml.h>

#include <iostream>     // ← std::cerr
#include <stdexcept>    // ← std::runtime_error

namespace ens {

namespace {

template <typename T>
T get(const YAML::Node& node, const std::string& key, const std::string& section) {
    const YAML::Node value = node[key];
    if (!value) throw std::runtime_error(section + "." + key + " manquant");
    return value.as<T>();
}
}  // namespace

Result Config::load(const std::string& path, Config& out) {
    try {
        const YAML::Node root = YAML::LoadFile(path);

        // section match
        const YAML::Node match = root["match"];
        out.match.duration_s           = get<double>(match, "duration_s", "match");
        out.match.attack_phase_start_s = get<double>(match, "attack_phase_start_s", "match");
        out.match.return_margin_s      = get<double>(match, "return_margin_s", "match");

        // section log
        const YAML::Node log = root["log"];
        out.log.global_level = get<std::string>(log, "global_level", "log");
        out.log.file         = get<bool>(log, "file", "log");
        out.log.dir          = get<std::string>(log, "dir", "log");
        for (const auto& entry : log["levels"]) {
            out.log.levels[entry.first.as<std::string>()] = entry.second.as<std::string>();
        }

    } catch (const std::exception& e) {
        std::cerr << "[CONFIG] " << e.what() << std::endl;
        return Result::Error;
    }
    return Result::Ok;
}

LogLevel Config::levelFor(const std::string& module) const {
    auto it = log.levels.find(module);
    if (it != log.levels.end()) return parseLogLevel(it->second);
    return parseLogLevel(log.global_level);
}

}  // namespace ens
