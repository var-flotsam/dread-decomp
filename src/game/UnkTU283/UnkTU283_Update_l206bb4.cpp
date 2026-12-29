// Unit 283: the update of a timed fader: when active, scales the time step (zero while the global pause
// flag is set), counts down its three timers (+0x110, +0x118 with a fade between two levels pushed to the
// model, +0x124 with a callback when it runs out), then lets the model update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFader.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU167.h"
#include "types.h"

void fn_710016a9cc(void* target, f32 level);
void fn_71001bbed0(void* model, f32 dt);

bool fn_7100206bb4(UnkFader* self, f32 dt) {
    if (!self->active)
        return false;
    if (g_unk_710b372a98->field_0x318367c)
        dt = 0.0f;
    f32 scale = fn_7100150e50();
    if (scale > 0.0f) {
        if (self->scaled && (!(scale + 0.01f >= 1.0f) || !(scale - 0.01f <= 1.0f))) {
            f32 limit = self->time_limit;
            if (limit > 0.0f) {
                f32 factor = !(limit <= 0.5f) ? (!(limit >= 1.0f) ? limit : 1.0f) : 0.5f;
                dt = dt * factor;
            } else {
                dt = scale * dt;
            }
        }
    }
    if (self->timer_a > 0.0f && self->timer_a < 3.4028235e38f) {
        self->timer_a = self->timer_a - dt;
        self->timer_a_running = self->timer_a > 0.0f;
    }
    if (self->timer_b > 0.0f) {
        f32 remaining = self->timer_b - dt;
        self->timer_b = remaining;
        if (remaining <= 0.0f) {
            bool restart = self->restart_b;
            self->timer_b = 0.0f;
            if (restart) {
                self->vf_0x50(false);
                remaining = self->timer_b;
            } else {
                remaining = 0.0f;
            }
        }
        f32 level = self->level_from;
        f32 ratio = remaining / self->duration;
        UnkFaderModel* model = self->model;
        f32 to = self->level_to;
        if (!(ratio >= 1.0f)) {
            if (ratio < 0.0f)
                level = to;
            else
            {
                f32 toward = to * (1.0f - ratio);
                level = level * ratio + toward;
            }
        }
        fn_710016a9cc(model->target, level);
    }
    if (self->timer_c > 0.0f) {
        f32 remaining = self->timer_c - dt;
        self->timer_c = remaining;
        if (remaining <= 0.0f) {
            self->timer_c = 0.0f;
            self->vf_0x50(self->arg_c);
        }
    }
    fn_71001bbed0(self->model, dt);
    return self->active;
}
