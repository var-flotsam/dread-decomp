// CCharClassEventScenarioComponent's unit: the per-frame update. Opens or closes the event when its conditions
// start or stop holding, runs the open and close timers, then the base update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "types.h"

struct UnkEventScenario_ovb0097;
struct UnkEventScenario_b49a2;
struct UnkScenarioComponent_l7e3db8;
struct UnkScenarioComponent_l7e3f6c;
struct UnkEventScenario_l7e2a88;
void fn_71007e3a8c(UnkEventScenario_ovb0097* self);
void fn_71007e41b8(UnkEventScenario_b49a2* self);
bool fn_71007e3db8(UnkScenarioComponent_l7e3db8* self);
bool fn_71007e3f6c(UnkScenarioComponent_l7e3f6c* self);

struct UnkEventScenario_l7e3c88 {
    u8 pad_0x0[0x1d0];
    f32 open_time;      // 0x1d0
    f32 close_time;     // 0x1d4
    f32 open_elapsed;   // 0x1d8
    f32 close_elapsed;  // 0x1dc
    u8 pad_0x1e0[4];
    bool field_0x1e4;
    u8 pad_0x1e5[8];
    bool field_0x1ed;
    bool open;  // 0x1ee
};
static_assert(__builtin_offsetof(UnkEventScenario_l7e3c88, open) == 0x1ee, "layout");

void fn_71007e3c88(UnkEventScenario_l7e3c88* self, f32 dt) {
    if (!fn_710024fbc8(self))
        return;
    bool active = fn_71007e3db8(reinterpret_cast<UnkScenarioComponent_l7e3db8*>(self)) ||
                  fn_71007e3f6c(reinterpret_cast<UnkScenarioComponent_l7e3f6c*>(self));
    const bool closed = !self->open;
    if (active && closed) {
        fn_71007e41b8(reinterpret_cast<UnkEventScenario_b49a2*>(self));
    } else if (!active && !closed) {
        self->close_elapsed = 0.0f;
        self->open = false;
        if (!self->field_0x1e4 && self->close_time < 0.0f)
            self->field_0x1ed = false;
    }
    if (!self->field_0x1e4) {
        if (self->open_time > 0.0f && self->open && self->open_time > self->open_elapsed) {
            self->open_elapsed += dt;
            if (self->open_elapsed >= self->open_time)
                fn_71007e3a8c(reinterpret_cast<UnkEventScenario_ovb0097*>(self));
        }
        if (self->close_time > 0.0f && !self->open && self->close_time > self->close_elapsed) {
            self->close_elapsed += dt;
            if (self->close_elapsed >= self->close_time)
                fn_71007e3a8c(reinterpret_cast<UnkEventScenario_ovb0097*>(self));
        }
    }
    fn_71007e35fc(reinterpret_cast<UnkEventScenario_l7e2a88*>(self), dt);
}
