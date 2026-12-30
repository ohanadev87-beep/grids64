#pragma once
#include "grids64/types.hpp"
#include <array>
#include <cstdint>
#include <vector>

namespace grids64 {

class Sequencer {
public:
    Sequencer();

    // Map pointer: floating point coordinates clamped to [0, 7].
    void setPointer(float x, float y);
    void movePointer(float deltaX, float deltaY);
    [[nodiscard]] MapPosition getPointer() const;
    void setPointerEnabled(bool enabled);
    [[nodiscard]] bool pointerEnabled() const;
    void setPointerMode(PointerMode mode);
    [[nodiscard]] PointerMode pointerMode() const;

    // Track controls.
    void setDensity(Channel channel, float value);
    [[nodiscard]] float getDensity(Channel channel) const;
    void setProbability(Channel channel, float value);
    [[nodiscard]] float getProbability(Channel channel) const;
    void setStepOffset(Channel channel, int steps);
    [[nodiscard]] int getStepOffset(Channel channel) const;
    void setSwing(Channel channel, float value);
    void setAccent(Channel channel, float value);
    void setEnabled(Channel channel, bool value);
    void setMute(Channel channel, bool value);
    void setSolo(Channel channel, bool value);
    [[nodiscard]] TrackParameters getTrackParameters(Channel channel) const;

    // Global parameters and transport.
    void setBpm(float bpm);
    [[nodiscard]] float bpm() const;
    void setPatternLength(std::uint8_t steps); // 1..64
    [[nodiscard]] std::uint8_t patternLength() const;
    void setVariation(float value);
    [[nodiscard]] float variation() const;
    void setSeed(std::uint32_t seed);
    [[nodiscard]] std::uint32_t seed() const;
    void start();
    void stop();
    void reset();
    [[nodiscard]] bool isRunning() const;
    [[nodiscard]] std::uint8_t currentStep() const;

    // Step-level event generation. Returns events for current step and advances.
    // Host should call at its own clock boundary.
    std::vector<TriggerEvent> processStep();

private:
    using Pattern = std::array<float, kMaxPatternSteps>;
    using Node = std::array<Pattern, kTrackCount>;
    std::array<Node, kMapNodeCount> map_{};
    std::array<TrackParameters, kTrackCount> tracks_{};

    MapPosition pointer_{};
    PointerMode pointerMode_{PointerMode::HostControlled};
    bool pointerEnabled_{true};
    float bpm_{120.0f};
    std::uint8_t patternLength_{16};
    float variation_{0.0f};
    std::uint32_t seed_{1};
    std::uint32_t rngState_{1};
    std::uint8_t currentStep_{0};
    bool running_{false};

    static std::size_t index(Channel channel);
    static float clamp01(float value);
    static float clampMap(float value);
    float random01();
    float interpolatedProbability(std::size_t track, std::uint8_t step) const;
    bool anySolo() const;
};

} // namespace grids64
