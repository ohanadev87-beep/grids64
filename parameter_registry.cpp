#include "grids64/parameter_registry.hpp"
#include <array>

namespace grids64 {
namespace {
constexpr std::array<ParameterInfo, 12> kParameters{{
    {"map.x", "Map X", ParameterType::Float, 0, 7, 0, 0.001f, "node", true, true},
    {"map.y", "Map Y", ParameterType::Float, 0, 7, 0, 0.001f, "node", true, true},
    {"global.bpm", "BPM", ParameterType::Float, 20, 300, 120, 0.01f, "bpm", true, false},
    {"global.pattern_length", "Pattern Length", ParameterType::Integer, 1, 64, 16, 1, "steps", true, false},
    {"global.variation", "Variation", ParameterType::Float, 0, 1, 0, 0.001f, "", true, true},
    {"track.density", "Track Density", ParameterType::Float, 0, 1, 0.5f, 0.001f, "", true, true},
    {"track.probability", "Track Probability", ParameterType::Float, 0, 1, 1, 0.001f, "", true, true},
    {"track.step_offset", "Track Step Offset", ParameterType::Integer, -64, 64, 0, 1, "steps", true, true},
    {"track.swing", "Track Swing", ParameterType::Float, -1, 1, 0, 0.001f, "", true, true},
    {"track.accent", "Track Accent", ParameterType::Float, 0, 2, 1, 0.001f, "", true, true},
    {"track.enabled", "Track Enabled", ParameterType::Boolean, 0, 1, 1, 1, "", true, false},
    {"track.mute", "Track Mute", ParameterType::Boolean, 0, 1, 0, 1, "", true, false},
}};
}
std::span<const ParameterInfo> parameterRegistry() { return kParameters; }
}
