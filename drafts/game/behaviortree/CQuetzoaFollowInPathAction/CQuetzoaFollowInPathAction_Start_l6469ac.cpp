// behaviortree::CQuetzoaFollowInPathAction: marks the action started and, when the owner's AI is a
// CQuetzoaAIComponent with a path, sends the owner's +0x298 target a kind-3 block to follow it.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "types.h"

extern void* g_unk_7101a59f90[];

struct UnkVec3_l6469ac {
    f32 x, y, z;
};

struct UnkPath_l6469ac {
    u8 pad_0x0[0x30];
    u8 field_0x30;
};

// A lazily resolved reference to the path: resolved through vf_0x10 while its state is 0.
struct UnkPathRef_l6469ac {
    void** vtable;
    u32 field_0x8;
    u8 pad_0xc[4];
    UnkPath_l6469ac* field_0x10;

    void vf_0x10() { reinterpret_cast<void (*)(UnkPathRef_l6469ac*)>(vtable[0x10 / 8])(this); }
};

// The AI's path: the reference to it and the point it starts from.
struct UnkPathFollow_l6469ac {
    UnkPathRef_l6469ac* ref;
    u8 pad_0x8[0x2c];
    UnkVec3_l6469ac field_0x34;

    UnkPath_l6469ac* Path() {
        if (!ref)
            return nullptr;
        u32 state = ref->field_0x8;
        UnkPath_l6469ac* path = ref->field_0x10;
        if (state == 0)
            ref->vf_0x10();
        return path;
    }
};

struct UnkQuetzoaAI_l6469ac {
    void** vtable;
    u8 pad_0x8[0x14ab8];
    UnkPathFollow_l6469ac field_0x14ac0;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkQuetzoaAI_l6469ac*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l6469ac, field_0x14ac0) == 0x14ac0, "");

// The kind-3 block handed to fn_71006f4b0c.
struct UnkParams3_l6469ac {
    void** vtable;
    UnkVec3_l6469ac field_0x8;
    u8 field_0x14;
    u8 pad_0x15[3];
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    void* field_0x38;
    u8 field_0x40;
    u8 pad_0x41[3];
    u32 field_0x44;
    u8 field_0x48;
    u8 pad_0x49[3];
    u32 field_0x4c;
    u8 field_0x50;
    u8 field_0x51;
    u8 field_0x52;
    u8 pad_0x53;
    UnkVec3_l6469ac field_0x54;
    u8 field_0x60;
};

struct UnkFollowInPathAction_l6469ac {
    u8 pad_0x0[0x18];
    UnkActor* owner;
    u8 pad_0x20[0x14];
    u8 field_0x34;
};

void fn_71006469ac(UnkFollowInPathAction_l6469ac* self) {
    self->field_0x34 = 1;
    UnkQuetzoaAI_l6469ac* ai = static_cast<UnkQuetzoaAI_l6469ac*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_7100649630()))
        ai = nullptr;
    void* sink = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!ai || !sink || !target)
        return;

    UnkParams3_l6469ac params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a59f90 + 2;
    __builtin_memset(&params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    params.field_0x40 = 0;
    params.field_0x48 = 0;
    params.field_0x50 = 0;
    params.field_0x52 = 0;
    __builtin_memset(&params.field_0x54, 0, 13);
    params.field_0x34 = 3;

    UnkPath_l6469ac* path = ai->field_0x14ac0.Path();
    if (!path)
        return;

    params.field_0x38 = &path->field_0x30;
    params.field_0x40 = 1;
    params.field_0x18 = 1.0f;
    params.field_0x1c = 1;
    params.field_0x44 = 1;
    params.field_0x48 = 1;
    params.field_0x4c = 1;
    params.field_0x50 = 1;
    params.field_0x51 = 1;
    params.field_0x52 = 1;
    params.field_0x54 = ai->field_0x14ac0.field_0x34;
    params.field_0x60 = 1;
    f32 dx = target->field_0x44 - self->owner->field_0x44;
    params.field_0x8.x = dx >= 0.0f ? 1.0f : -1.0f;
    params.field_0x8.y = 0.0f;
    params.field_0x8.z = 0.0f;
    params.field_0x14 = 1;
    fn_71006f4b0c(sink, &params, 1);
}
