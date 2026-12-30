#include "grids64/api.h"
#include "grids64/sequencer.hpp"
#include <algorithm>
#include <new>
#include <vector>

struct grids64_handle { grids64::Sequencer sequencer; };

static grids64::Channel channelFrom(uint8_t c) {
    return static_cast<grids64::Channel>(std::min<uint8_t>(c, 5));
}

extern "C" {
grids64_handle* grids64_create(void) { return new (std::nothrow) grids64_handle{}; }
void grids64_destroy(grids64_handle* h) { delete h; }
void grids64_set_pointer(grids64_handle* h, float x, float y) { if (h) h->sequencer.setPointer(x, y); }
void grids64_move_pointer(grids64_handle* h, float dx, float dy) { if (h) h->sequencer.movePointer(dx, dy); }
void grids64_set_density(grids64_handle* h, uint8_t c, float d) { if (h) h->sequencer.setDensity(channelFrom(c), d); }
void grids64_set_step_offset(grids64_handle* h, uint8_t c, int s) { if (h) h->sequencer.setStepOffset(channelFrom(c), s); }
void grids64_set_bpm(grids64_handle* h, float bpm) { if (h) h->sequencer.setBpm(bpm); }
void grids64_set_pattern_length(grids64_handle* h, uint8_t s) { if (h) h->sequencer.setPatternLength(s); }
void grids64_start(grids64_handle* h) { if (h) h->sequencer.start(); }
void grids64_stop(grids64_handle* h) { if (h) h->sequencer.stop(); }
void grids64_reset(grids64_handle* h) { if (h) h->sequencer.reset(); }
uint32_t grids64_process_step(grids64_handle* h, uint8_t* channels, uint8_t* steps, float* velocities, uint32_t capacity) {
    if (!h || !channels || !steps || !velocities || capacity == 0) return 0;
    auto events = h->sequencer.processStep();
    const auto count = std::min<std::size_t>(events.size(), capacity);
    for (std::size_t i = 0; i < count; ++i) {
        channels[i] = static_cast<uint8_t>(events[i].channel);
        steps[i] = events[i].step;
        velocities[i] = events[i].velocity;
    }
    return static_cast<uint32_t>(count);
}
}
