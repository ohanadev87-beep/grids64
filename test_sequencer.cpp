#include "grids64/sequencer.hpp"
#include "grids64/parameter_registry.hpp"
#include <cassert>

int main() {
    grids64::Sequencer seq;
    seq.setPointer(7.0f, 7.0f);
    auto p = seq.getPointer();
    assert(p.x == 7.0f && p.y == 7.0f);
    seq.movePointer(-2.0f, -3.0f);
    p = seq.getPointer();
    assert(p.x == 5.0f && p.y == 4.0f);

    seq.setStepOffset(grids64::Channel::Snare, -3);
    assert(seq.getStepOffset(grids64::Channel::Snare) == -3);
    seq.setDensity(grids64::Channel::Kick, 2.0f);
    assert(seq.getDensity(grids64::Channel::Kick) == 1.0f);
    seq.setPatternLength(0);
    assert(seq.patternLength() == 1);

    assert(!grids64::parameterRegistry().empty());
    seq.start();
    auto events = seq.processStep();
    (void)events;
    assert(seq.currentStep() == 0); // length 1 wraps
    seq.stop();
    assert(seq.processStep().empty());
    return 0;
}
