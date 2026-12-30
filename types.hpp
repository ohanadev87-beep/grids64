#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace grids64 {

inline constexpr std::size_t kTrackCount = 6;
inline constexpr std::size_t kMapSize = 8;
inline constexpr std::size_t kMapNodeCount = 64;
inline constexpr std::size_t kMaxPatternSteps = 64;

enum class Channel : std::uint8_t { Kick, Snare, Hat, Perc1, Perc2, Perc3 };
enum class PointerMode : std::uint8_t { Static, HostControlled, AutoScan, RandomWalk, Loop };

constexpr std::string_view channelName(Channel c) {
    switch (c) {
        case Channel::Kick: return "Kick";
        case Channel::Snare: return "Snare";
        case Channel::Hat: return "Hat";
        case Channel::Perc1: return "Perc1";
        case Channel::Perc2: return "Perc2";
        case Channel::Perc3: return "Perc3";
    }
    return "Unknown";
}

struct MapPosition { float x{0.0f}; float y{0.0f}; };

struct TriggerEvent {
    Channel channel{Channel::Kick};
    std::uint8_t step{0};
    float velocity{1.0f};        // normalized 0..1
    std::uint32_t tickOffset{0}; // relative to this step; scaffold currently 0
};

struct TrackParameters {
    float density{0.5f};          // 0..1
    float probability{1.0f};      // 0..1
    float swing{0.0f};            // -1..1; applied by future tick scheduler
    float accent{1.0f};           // 0..2
    int stepOffset{0};            // signed steps, wraps by pattern length
    bool enabled{true};
    bool muted{false};
    bool solo{false};
};

} // namespace grids64
