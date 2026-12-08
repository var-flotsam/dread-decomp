// Unit 811 (CEmmyAIComponent): on a pending transition, checks how far the target point is from the enemy
// movement and switches state when it is within range or directly behind.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkRanges_l54f8e8 {
    u8 pad_0x0[0x194];
    f32 field_0x194;
    f32 field_0x198;
};

struct UnkRangeSource_l54f8e8;

struct UnkRangeSourceVtbl_l54f8e8 {
    void* pad_0x0[0xd8 / 8];
    UnkRanges_l54f8e8* (*vf_0xd8)(UnkRangeSource_l54f8e8*);
};

struct UnkRangeSource_l54f8e8 {
    UnkRangeSourceVtbl_l54f8e8* vtable;
};

struct UnkMovement_l54f8e8 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x974 - 0x8];
    f32 field_0x974;
    f32 field_0x978;
    u8 pad_0x97c[0x9dc - 0x97c];
    f32 field_0x9dc;
    f32 field_0x9e0;
};

struct UnkOwner_l54f8e8 {
    u8 pad_0x0[0x1f0];
    UnkMovement_l54f8e8* field_0x1f0;
};

struct UnkTransition_l54f8e8 {
    bool field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    s32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    UnkRangeSource_l54f8e8* field_0x18;
};

struct UnkEmmyAI_l54f8e8 {
    u8 pad_0x0[0x30];
    UnkOwner_l54f8e8* field_0x30;
    u8 pad_0x38[0x29ec8 - 0x38];
    UnkTransition_l54f8e8 field_0x29ec8;
};

void fn_710055aaa0(UnkEmmyAI_l54f8e8* self, u32 mode, void* arg);

inline void SwitchState(UnkEmmyAI_l54f8e8* self, u32 mode) {
    UnkTransition_l54f8e8& t = self->field_0x29ec8;
    s32 cur = t.field_0x4;
    s32 next = t.field_0x8;
    t.field_0x0 = false;
    t.field_0xc = cur;
    t.field_0x4 = next;
    fn_710055aaa0(self, mode, nullptr);
}

void fn_710054f8e8(UnkEmmyAI_l54f8e8* self) {
    UnkTransition_l54f8e8& t = self->field_0x29ec8;
    if (!t.field_0x0)
        return;
    UnkMovement_l54f8e8* movement = self->field_0x30->field_0x1f0;
    if (!movement)
        return;
    if (!fn_710009d50c(movement->vf_0x0(), fn_71010c74e0()))
        return;
    if (fn_71010cc3a4(movement) != 1)
        return;

    f32 mx = movement->field_0x974;
    f32 my = movement->field_0x978;
    s32 state = t.field_0x4;
    UnkRanges_l54f8e8* ranges = t.field_0x18->vtable->vf_0xd8(t.field_0x18);
    f32 dx = t.field_0x10 - mx;
    f32 dy = t.field_0x14 - my;
    f32 range = state == 1 ? ranges->field_0x198 : ranges->field_0x194;
    f32 dist2 = dx * dx + dy * dy;

    bool in_range;
    u32 mode;
    if (dist2 < 1000000.0f && !(dist2 < range * range)) {
        f32 dot = dx * movement->field_0x9dc + dy * movement->field_0x9e0;
        f32 dot2 = dot * dot;
        in_range = dot < 0.0f && dist2 <= dot2 + 0.1f && dist2 >= dot2 - 0.1f;
        mode = 0;
    } else {
        in_range = dist2 < range * range;
        mode = 1;
    }
    if (in_range)
        SwitchState(self, mode);
}
