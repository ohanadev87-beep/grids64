#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct grids64_handle grids64_handle;

grids64_handle* grids64_create(void);
void grids64_destroy(grids64_handle* handle);

void grids64_set_pointer(grids64_handle* handle, float x, float y);
void grids64_move_pointer(grids64_handle* handle, float dx, float dy);
void grids64_set_density(grids64_handle* handle, uint8_t channel, float density);
void grids64_set_step_offset(grids64_handle* handle, uint8_t channel, int steps);
void grids64_set_bpm(grids64_handle* handle, float bpm);
void grids64_set_pattern_length(grids64_handle* handle, uint8_t steps);
void grids64_start(grids64_handle* handle);
void grids64_stop(grids64_handle* handle);
void grids64_reset(grids64_handle* handle);

// Returns number of events written, capped by capacity.
// channels/steps/velocities are caller-owned arrays.
uint32_t grids64_process_step(grids64_handle* handle, uint8_t* channels,
                              uint8_t* steps, float* velocities, uint32_t capacity);

#ifdef __cplusplus
}
#endif
