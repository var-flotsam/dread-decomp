// Unit 253: starts or restarts the timed colour blend of a slot (id, kind, mode) from the slot's present
// colour, clamped to be non-negative, to the given one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/UnkSlots.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;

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

static inline f32 ClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

// The colour of the slot, each component clamped to be non-negative (as fn_71001c287c).
static inline bool GetSlotColour(UnkSlots* self, u32 id, u32 kind, CColor4F* out, u32 mode) {
    CVector4D box = {};
    bool found = fn_71001997c8(self->info, id, kind, &box, mode);
    CColor4F clamped;
    clamped.r = ClampPositive(box.x);
    clamped.g = ClampPositive(box.y);
    clamped.b = ClampPositive(box.z);
    clamped.a = ClampPositive(box.w);
    *out = clamped;
    return found;
}

// Starts the blend of the slot `id` (kind, mode): a running blend of the same slot is restarted; otherwise a
// free one is taken, if fewer than nine run. False when no blend is free.
static inline bool StartBlend(UnkSlots* self, u32 id, u32 kind, const CColor4F* from, const CColor4F* to,
                              f32 duration, u32 mode) {
    u32 count = self->count;
    const bool room = count < 9;
    u64 i = 0;
    bool running = false;
    s32 index = count;
    for (; i < count; ++i) {
        UnkSlotBlend* blend = UnkBlendAt(self, i);
        if (blend->id == id && blend->kind == kind) {
            bool same = blend->mode == mode;
            if (same)
                index = i;
            running |= same;
        }
    }
    bool ok = room || running;
    if (ok) {
        if (!running)
            self->count = count + 1;
        UnkSlotBlend* blend = UnkBlendAt(self, index);
        blend->from = *from;
        blend->to = *to;
        blend->time = duration;
        blend->duration = duration;
        blend->id = id;
        blend->kind = kind;
        blend->mode = mode;
    }
    return ok;
}

// False when the slot is unknown or no blend is free.
bool fn_71001c2ec0(void* target, u32 id, u32 kind, CVector4D* colour, f32 time, u32 mode) {
    UnkSlots* self = static_cast<UnkSlots*>(target);
    CColor4F current(1.0f, 1.0f, 1.0f, 1.0f);
    if (!GetSlotColour(self, id, kind, &current, mode))
        return false;
    return StartBlend(self, id, kind, &current, reinterpret_cast<const CColor4F*>(colour), time, mode);
}
