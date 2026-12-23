// CCharClassBigFistAttack's unit: picks a value from the owner's AI (+0x240) clamped against a fallback.
// Names and layouts are placeholders.
#include "game/CCharClassBigFistAttack.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkBigFistValue_l3e28d0 {
    f32 value;
};

struct UnkBigFistTunable_l3e28d0 {
    u8 pad_0x0[0x28];
    UnkBigFistValue_l3e28d0 field_0x28;
};

struct UnkBigFistAI_l3e28d0;
struct UnkBigFistAIVtable_l3e28d0 {
    u8 pad_0x0[0x3c8];
    f32 (*fn_0x3c8)(UnkBigFistAI_l3e28d0*);
};
struct UnkBigFistAI_l3e28d0 {
    const UnkBigFistAIVtable_l3e28d0* vtable;
};

struct UnkBigFistOwner_l3e28d0 {
    u8 pad_0x0[0x240];
    UnkGoliathAI_b58a3* field_0x240;
};

struct UnkBigFistSelf_l3e28d0 {
    u8 pad_0x0[0x44];
    UnkBigFistValue_l3e28d0 field_0x44;
};

f32 fn_71003e28d0(UnkBigFistSelf_l3e28d0* self, UnkBigFistOwner_l3e28d0* owner) {
    if (!owner)
        return 0.0f;
    UnkGoliathAI_b58a3* ai = owner->field_0x240;
    f32 out = -1.0f;
    if (!ai)
        return 0.0f;
    if (!fn_71010fc68c(ai, &out))
        return 0.0f;
    UnkBigFistValue_l3e28d0 fallback = self->field_0x44.value < 0.0f
                                           ? reinterpret_cast<UnkBigFistTunable_l3e28d0*>(&g_tunable_char_class_big_fist_attack)->field_0x28
                                           : self->field_0x44;
    if (!(out + 10.0f >= 0.0f) || !(out + -10.0f <= 0.0f))
        return fallback.value;
    UnkBigFistAI_l3e28d0* a = reinterpret_cast<UnkBigFistAI_l3e28d0*>(ai);
    f32 value = a->vtable->fn_0x3c8(a);
    return value < fallback.value ? fallback.value : value;
}
