// Unit 2765 (tools/tu_map.py): a colour fade on a GUI object held through a weak handle. The constructor
// takes the weak handle of its owner; the update copies the object's colour (+0xa0) when it is flagged
// pending, then blends from it towards the target colour over the duration (fn_71011c1764 blends, the
// result goes to the object through fn_71011cfc24) and, once the time is up, parks the timer
// (elapsed 0, duration -1).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFadeColor_b0242.h"
#include "game/UnkFade_b0242.h"
#include "game/UnkTU2746.h"
#include "game_s2/WeakHandle.h"
#include "../../game_s7/UnkGuiS7.h"
#include "types.h"

extern void* g_unk_7101cb7168[];

// The values a target keeps at +0xa0 (a colour).
struct UnkFadeTarget_b0242 {
    u8 pad_0x0[0xa0];
    UnkFadeColor_b0242 field_0xa0;
};

void fn_7101202d1c(UnkFade_b0242* self, UnkWeakTarget* owner) {
    self->field_0x8 = false;
    self->vtable = &g_unk_7101cb7168[2];
    self->field_0xc = UnkFadeColor_b0242{};
    self->field_0x1c = UnkFadeColor_b0242{};
    self->field_0x2c = 0.0f;
    self->field_0x30 = -1.0f;
    WeakHandle* handle = GetWeakHandle(owner);
    self->field_0x38 = nullptr;
    AssignRef(&self->field_0x38, handle);
}

void fn_7101202eec(UnkFade_b0242* self, f32 dt) {
    if (self->field_0x8) {
        UnkFadeTarget_b0242* target = self->field_0x38 ? reinterpret_cast<UnkFadeTarget_b0242*>(self->field_0x38->target) : nullptr;
        self->field_0xc = target->field_0xa0;
        self->field_0x2c = 0.0f;
        self->field_0x8 = false;
    }
    f32 duration = self->field_0x30;
    if (duration > 0.0f) {
        f32 elapsed = self->field_0x2c;
        elapsed += dt;
        self->field_0x2c = elapsed;
        f32 t = elapsed / duration;
        f32 clamped = !(t >= 1.0f) ? t : 1.0f;
        // (the compare is `hi`: true for a NaN too)
        f32 blend = (t > 0.0f || t != t) ? clamped : 0.0f;
        UnkFadeColor_b0242 color = fn_71011c1764(&self->field_0xc, &self->field_0x1c, blend);
        unk_gui::fn_71011cfc24(self->field_0x38 ? reinterpret_cast<unk_gui::UnkGuiObj*>(self->field_0x38->target) : nullptr,
                               reinterpret_cast<const unk_gui::UnkColor&>(color), 0);
        if (self->field_0x2c > self->field_0x30 + -1.1920929e-7f) {
            self->field_0x2c = 0.0f;
            self->field_0x30 = -1.0f;
        }
    }
}
