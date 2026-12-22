// Unit 253: starts or restarts the timed colour blend of the slot registered under `key` (kind, mode),
// from one given colour to another over a duration. Names and layouts are placeholders.
#include "base/color/CColor4F.h"
#include "game/UnkSlots.h"
#include "game/UnkTU218.h"
#include "types.h"

using base::color::CColor4F;

// A blend of a slot's colour: the entries of UnkSlots seen whole.
struct UnkSlotBlend {
    CColor4F from;
    CColor4F to;
    f32 time;  // left, counting down to 0
    f32 duration;
    u32 id;
    u32 kind;
    u32 mode;
};
static_assert(__builtin_offsetof(UnkSlotBlend, id) == 0x28, "UnkSlotBlend placeholder layout");

static inline UnkSlotBlend* UnkBlendAt(UnkSlots* self, u64 i) {
    return reinterpret_cast<UnkSlotBlend*>(self->entries[i]);
}

// A running blend of the same slot is restarted; otherwise a free one is taken, if fewer than nine
// run. False when the slot is unknown or no blend is free.
bool fn_71001c2d7c(UnkSlots* self, f32 duration, u64 key, u32 kind, const CColor4F* from, const CColor4F* to,
                   u32 mode) {
    u32 id = 0;
    if (!fn_7100199d88(self->info, &key, &id))
        return false;
    u32 found = id;
    u32 count = self->count;
    s32 index = count;
    bool running = false;
    for (u64 i = 0; i < count; ++i) {
        UnkSlotBlend* blend = UnkBlendAt(self, i);
        if (blend->id == found && blend->kind == kind) {
            bool same = blend->mode == mode;
            if (same)
                index = i;
            running |= same;
        }
    }
    if (!running && count >= 9)
        return false;
    if (!running)
        self->count = count + 1;
    UnkSlotBlend* blend = UnkBlendAt(self, index);
    blend->from = *from;
    blend->to = *to;
    blend->time = duration;
    blend->duration = duration;
    blend->id = found;
    blend->kind = kind;
    blend->mode = mode;
    return true;
}
