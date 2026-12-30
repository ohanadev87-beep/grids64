#include "grids64/sequencer.hpp"
#include <algorithm>
#include <cmath>

namespace grids64 {

std::size_t Sequencer::index(Channel c) { return static_cast<std::size_t>(c); }
float Sequencer::clamp01(float v) { return std::clamp(v, 0.0f, 1.0f); }
float Sequencer::clampMap(float v) { return std::clamp(v, 0.0f, 7.0f); }

Sequencer::Sequencer() {
    // Deterministic starter map: each node's six channels have distinct base rhythms.
    // Replace/extend with authored or imported groove data as the map is developed.
    for (std::size_t y = 0; y < kMapSize; ++y) {
        for (std::size_t x = 0; x < kMapSize; ++x) {
            auto& node = map_[y * kMapSize + x];
            for (std::size_t t = 0; t < kTrackCount; ++t) {
                for (std::size_t s = 0; s < kMaxPatternSteps; ++s) {
                    const auto phase = (s + (x * (t + 1)) + (y * (t + 2))) % (2 + (t % 5));
                    float p = (phase == 0) ? 0.92f : 0.08f;
                    if (t == 0) p = (s % 4 == 0) ? 0.98f : ((x + y) % 3 == 0 ? 0.12f : 0.02f);
                    if (t == 1) p = (s % 8 == 4) ? 0.9f : ((s % 8 == 0) ? 0.18f : 0.03f);
                    if (t == 2) p = (s % 2 == 0) ? (0.35f + 0.07f * float(x)) : 0.12f;
                    node[t][s] = clamp01(p);
                }
            }
        }
    }
}

void Sequencer::setPointer(float x, float y) { pointer_ = {clampMap(x), clampMap(y)}; }
void Sequencer::movePointer(float dx, float dy) { setPointer(pointer_.x + dx, pointer_.y + dy); }
MapPosition Sequencer::getPointer() const { return pointer_; }
void Sequencer::setPointerEnabled(bool v) { pointerEnabled_ = v; }
bool Sequencer::pointerEnabled() const { return pointerEnabled_; }
void Sequencer::setPointerMode(PointerMode m) { pointerMode_ = m; }
PointerMode Sequencer::pointerMode() const { return pointerMode_; }

void Sequencer::setDensity(Channel c, float v) { tracks_[index(c)].density = clamp01(v); }
float Sequencer::getDensity(Channel c) const { return tracks_[index(c)].density; }
void Sequencer::setProbability(Channel c, float v) { tracks_[index(c)].probability = clamp01(v); }
float Sequencer::getProbability(Channel c) const { return tracks_[index(c)].probability; }
void Sequencer::setStepOffset(Channel c, int v) { tracks_[index(c)].stepOffset = std::clamp(v, -64, 64); }
int Sequencer::getStepOffset(Channel c) const { return tracks_[index(c)].stepOffset; }
void Sequencer::setSwing(Channel c, float v) { tracks_[index(c)].swing = std::clamp(v, -1.0f, 1.0f); }
void Sequencer::setAccent(Channel c, float v) { tracks_[index(c)].accent = std::clamp(v, 0.0f, 2.0f); }
void Sequencer::setEnabled(Channel c, bool v) { tracks_[index(c)].enabled = v; }
void Sequencer::setMute(Channel c, bool v) { tracks_[index(c)].muted = v; }
void Sequencer::setSolo(Channel c, bool v) { tracks_[index(c)].solo = v; }
TrackParameters Sequencer::getTrackParameters(Channel c) const { return tracks_[index(c)]; }

void Sequencer::setBpm(float v) { bpm_ = std::clamp(v, 20.0f, 300.0f); }
float Sequencer::bpm() const { return bpm_; }
void Sequencer::setPatternLength(std::uint8_t v) { patternLength_ = std::clamp<std::uint8_t>(v, 1, 64); currentStep_ %= patternLength_; }
std::uint8_t Sequencer::patternLength() const { return patternLength_; }
void Sequencer::setVariation(float v) { variation_ = clamp01(v); }
float Sequencer::variation() const { return variation_; }
void Sequencer::setSeed(std::uint32_t v) { seed_ = v; rngState_ = v ? v : 1; }
std::uint32_t Sequencer::seed() const { return seed_; }
void Sequencer::start() { running_ = true; }
void Sequencer::stop() { running_ = false; }
void Sequencer::reset() { currentStep_ = 0; rngState_ = seed_ ? seed_ : 1; }
bool Sequencer::isRunning() const { return running_; }
std::uint8_t Sequencer::currentStep() const { return currentStep_; }

float Sequencer::random01() {
    // xorshift32 deterministic PRNG
    rngState_ ^= rngState_ << 13;
    rngState_ ^= rngState_ >> 17;
    rngState_ ^= rngState_ << 5;
    return float(rngState_) / float(0xFFFFFFFFu);
}

float Sequencer::interpolatedProbability(std::size_t track, std::uint8_t step) const {
    const float x = pointerEnabled_ ? pointer_.x : 0.0f;
    const float y = pointerEnabled_ ? pointer_.y : 0.0f;
    const auto x0 = static_cast<std::size_t>(std::floor(x));
    const auto y0 = static_cast<std::size_t>(std::floor(y));
    const auto x1 = std::min(x0 + 1, kMapSize - 1);
    const auto y1 = std::min(y0 + 1, kMapSize - 1);
    const float fx = x - float(x0), fy = y - float(y0);
    const float p00 = map_[y0 * kMapSize + x0][track][step];
    const float p10 = map_[y0 * kMapSize + x1][track][step];
    const float p01 = map_[y1 * kMapSize + x0][track][step];
    const float p11 = map_[y1 * kMapSize + x1][track][step];
    const float a = p00 + (p10 - p00) * fx;
    const float b = p01 + (p11 - p01) * fx;
    return a + (b - a) * fy;
}

bool Sequencer::anySolo() const {
    return std::any_of(tracks_.begin(), tracks_.end(), [](const auto& t) { return t.solo; });
}

std::vector<TriggerEvent> Sequencer::processStep() {
    std::vector<TriggerEvent> events;
    if (!running_) return events;
    events.reserve(kTrackCount);
    const bool soloActive = anySolo();

    for (std::size_t t = 0; t < kTrackCount; ++t) {
        const auto& params = tracks_[t];
        if (!params.enabled || params.muted || (soloActive && !params.solo)) continue;

        int shifted = (int(currentStep_) + params.stepOffset) % int(patternLength_);
        if (shifted < 0) shifted += patternLength_;
        const auto step = static_cast<std::uint8_t>(shifted);

        float base = interpolatedProbability(t, step);
        // Density scales pattern likelihood. Variation adds bounded probability perturbation.
        base *= params.density;
        base = clamp01(base + (random01() - 0.5f) * variation_);
        base *= params.probability;

        if (random01() < base) {
            const float velocity = clamp01(params.accent * (0.75f + 0.25f * random01()));
            events.push_back({static_cast<Channel>(t), currentStep_, velocity, 0});
        }
    }

    currentStep_ = static_cast<std::uint8_t>((currentStep_ + 1) % patternLength_);
    return events;
}

} // namespace grids64
