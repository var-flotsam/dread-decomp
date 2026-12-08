// CBossAIComponent unit: tints the boss's colour slots by the given value (their stored colours when it
// is about zero), over `time` when that is positive. Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlots.h"
#include "game/UnkTU253.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;

// The id of the character class whose colours fade differently (slot 0x6f0 of the id table, which
// include/game/UnkGameManagerIdTable.h does not name yet).
inline const CStrId& FadeClassId_l3adc50() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return reinterpret_cast<const CStrId&>(s_table.pad_0x630[0x6f0 - 0x630]);
}

struct UnkCharClassObj_l3adc50 {
    void** vtable;
    u8 pad_0x8[0x90];
    CStrId name;  // +0x98

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkCharClassObj_l3adc50*)>(vtable[0])(this);
    }
};

struct UnkBossOwner_l3adc50 {
    u8 pad_0x0[0x28];
    UnkCharClassObj_l3adc50* char_class;  // +0x28
};

struct UnkColourTarget_l3adc50 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // +0x138
};

struct UnkColourLinkSub_l3adc50 {
    u8 pad_0x0[0x50];
    UnkColourTarget_l3adc50* target;  // +0x50
};

struct UnkColourLink_l3adc50 {
    u8 pad_0x0[0x228];
    UnkColourLinkSub_l3adc50* field_0x228;
};

struct UnkColourEntry_l3adc50 {
    u32 field_0x0;
    u32 id;
    CVector4D colour;
};

struct UnkBossColour_l3adc50 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBossOwner_l3adc50* owner;  // +0x30
    u8 pad_0x38[0x147dc];
    u32 entry_count;                    // +0x14814
    UnkColourEntry_l3adc50 entries[8];  // +0x14818
};
static_assert(__builtin_offsetof(UnkBossColour_l3adc50, entries) == 0x14818, "layout");

static inline f32 Positive(f32 v) { return v <= 0.0f ? 0.0f : v; }

// Sets slot `id` to `colour`, blending over `time` when it is positive.
static inline void SetColour(UnkColourTarget_l3adc50* target, u32 id, CVector4D* colour, f32 time) {
    if (time > 0.0f)
        fn_71001c2ec0(target->slots, id, 2, colour, 1, time);
    else
        fn_71001c2764(target->slots, id, 2, colour, 1, true);
}

struct UnkBossColorAI_ovb0102;
struct UnkBossColorLink_ovb0102;

void fn_71003adc50(UnkBossColorAI_ovb0102* ai, UnkBossColorLink_ovb0102* link_arg, f32 value, f32 time) {
    UnkBossColour_l3adc50* self = reinterpret_cast<UnkBossColour_l3adc50*>(ai);
    UnkColourLink_l3adc50* link = reinterpret_cast<UnkColourLink_l3adc50*>(link_arg);
    UnkColourTarget_l3adc50* target = link->field_0x228->target;
    if (!target)
        return;

    if (value + 0.001f >= 0.0f && value - 0.001f <= 0.0f) {
        for (u32 i = 0; i < self->entry_count; i++) {
            UnkColourEntry_l3adc50* e = &self->entries[i];
            SetColour(target, e->id, &e->colour, time);
        }
        return;
    }

    UnkCharClassObj_l3adc50* obj = self->owner->char_class;
    UnkCharClassObj_l3adc50* cls = obj && fn_710009d50c(obj->vf_0x0(), fn_71011abbd4()) ? obj : nullptr;
    if (cls->name == FadeClassId_l3adc50()) {
        f32 t = value < 0.5f ? fn_7100076020(value * 2.0f, "i2") : 0.0f;
        for (u32 i = 0; i < self->entry_count; i++) {
            UnkColourEntry_l3adc50* e = &self->entries[i];
            f32 g = e->colour.y + (0.1f - e->colour.y) * value;
            f32 r = e->colour.x;
            if (value > 0.5f)
                r += (value - 0.5f) * (0.4f - r) * 2.0f;
            f32 b = t * (e->colour.z - 0.1f) + 0.1f;
            f32 a = e->colour.w;
            CVector4D colour = {Positive(r), Positive(g), Positive(b), Positive(a)};
            SetColour(target, e->id, &colour, time);
        }
    } else {
        f32 t = fn_7100076020(value, "i2");
        for (u32 i = 0; i < self->entry_count; i++) {
            UnkColourEntry_l3adc50* e = &self->entries[i];
            f32 g = e->colour.y - e->colour.y * value;
            f32 b = t * e->colour.z;
            f32 a = e->colour.w;
            CVector4D colour = {Positive((1.0f - t) * 0.6f), Positive(g), Positive(b), Positive(a)};
            SetColour(target, e->id, &colour, time);
        }
    }
}
