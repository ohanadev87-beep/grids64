# Grids64

A host-controllable, Grids-inspired six-track generative trigger sequencer library.

## Current scaffold (v0.1)

- Six tracks: Kick, Snare, Hat, Perc1, Perc2, Perc3
- 8×8 map pointer with direct set and incremental move
- Per-track density, probability, mute/solo, and integer step offset
- Host BPM, pattern length, variation, seed, and transport controls
- Timestamped trigger event output from `processStep()`
- Parameter registry with IDs and metadata
- C ABI starter wrapper
- CMake build and basic tests

The rhythm nodes currently contain deterministic starter patterns generated from node coordinates. This is a functional scaffold, **not yet a faithful port of Mutable Instruments Grids' original algorithm or final 64-node groove library**.

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## API design notes

- `processStep()` is a step-level API for early integration and testing.
- For production audio-thread integration, implement a block/tick event scheduler that consumes host clock/sample position and writes into a preallocated event buffer.
- Host changes should be queued or applied at safe processing boundaries; do not call setters concurrently with `processStep()` without synchronization.
- The host owns audio rendering, samples, MIDI routing, and UI.
- Pointer coordinates are floating point in `[0, 7]`; map interpolation is bilinear.
- Track step offsets wrap by the configured pattern length.
