// CCubeMapComponent's unit: sets the intensity, optionally scaled by the current one, either at once
// (written to both render objects) or as a fade over a duration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCubeMapComponent.h"
#include "types.h"

struct UnkCubeMapRenderData_l79fc24 {
    u8 pad_0x0[0x7c];
    f32 intensity;  // 0x7c
};

struct UnkCubeMapRender_l79fc24 {
    u8 pad_0x0[0x128];
    UnkCubeMapRenderData_l79fc24* data;  // 0x128
};

struct UnkCubeMapFade_l79fc24 {
    f32 current;   // 0x0
    f32 start;     // 0x4
    f32 target;    // 0x8
    f32 duration;  // 0xc
    f32 elapsed;   // 0x10

    void Begin(f32 value, f32 time) {
        start = current;
        target = value;
        duration = time;
        elapsed = 0.0f;
    }

    void Set(f32 value) {
        target = value;
        start = value;
        current = value;
    }
};

struct UnkLight_la7d13c {
    u8 pad_0x0[0x50];
    UnkCubeMapRender_l79fc24* render_a;  // 0x50
    u8 pad_0x58[0x8];
    UnkCubeMapRender_l79fc24* render_b;  // 0x60
    u8 pad_0x68[0x8];
    UnkCubeMapFade_l79fc24 fade;  // 0x70

    void Apply(f32 value) {
        fade.Set(value);
        render_a->data->intensity = value;
        render_b->data->intensity = value;
    }
};

void fn_710079fc24(UnkLight_la7d13c* self, bool relative, f32 intensity, f32 duration) {
    f32 current = self->render_b->data->intensity;
    if (duration <= 0.001f) {
        if (relative) {
            self->Apply(current * intensity);
        } else {
            self->Apply(intensity);
        }
        return;
    }
    if (relative) {
        self->fade.Begin(current * intensity, duration);
        return;
    }
    self->fade.Begin(intensity, duration);
}
