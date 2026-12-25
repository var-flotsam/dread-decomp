// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU39.h"
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"

struct Unk1_7100b03c88 {
    s32 field_0x0;  // 0x0
    s32 field_0x4;  // 0x4
};

struct Unk0_7100b03c88 {
    Unk1_7100b03c88* field_0x0;  // 0x0
    s32 field_0x8;                   // 0x8
    f32 field_0xc;                   // 0xc
    bool field_0x10;                 // 0x10
    bool field_0x11;                 // 0x11
    u8 pad_0x12[0x6];
    base::DeferredSet<base::DeferredCallback<bool>> field_0x18;  // 0x18
    base::DeferredSet<base::DeferredCallback<bool>> field_0x98;  // 0x98
};

extern f32 g_unk_710164b8c8;
void fn_7100b0452c(Unk1_7100b03c88* track, s32 frame, bool looped, Unk0_7100b03c88* player, void* arg);

// The player and the object it animates, as the caller names them (GUI/CDisplayObject/CDisplayObject_Update_b44.cpp).
struct UnkGuiObjectSub_b44a3;
struct UnkGuiDisplayObject;

void fn_7100b03c88(UnkGuiObjectSub_b44a3* sub, UnkGuiDisplayObject* arg, f32 dt) {
    Unk0_7100b03c88* self = reinterpret_cast<Unk0_7100b03c88*>(sub);
    Unk1_7100b03c88* track = self->field_0x0;
    if (track == nullptr)
        return;
    if (self->field_0x11)
        return;

    f32 time = self->field_0xc + dt;
    s32 old = self->field_0x8;
    f32 step = g_unk_710164b8c8;
    s32 frames = (s32)(time / step);
    self->field_0x8 = old + frames;
    self->field_0xc = time - step * (f32)frames;

    bool looped = false;
    if (self->field_0x8 >= track->field_0x0) {
        if (track->field_0x4 >= 0) {
            self->field_0x8 = track->field_0x4;
            looped = true;
        } else {
            self->field_0x11 = true;
            self->field_0x8 = track->field_0x0 - 1;
        }
    }

    if (self->field_0x10 || old != self->field_0x8) {
        fn_7100b0452c(track, self->field_0x8, looped, self, arg);
        self->field_0x10 = false;
    }

    if (looped) {
        bool value = true;
        fn_71000303c0(&self->field_0x98, &value);
    } else if (self->field_0x11) {
        bool value = true;
        fn_71000303c0(&self->field_0x18, &value);
    }
}
