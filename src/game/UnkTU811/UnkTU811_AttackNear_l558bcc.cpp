// UnkTU811 (CEmmyAIComponent's unit): reports an event at a place to the EMMI. With the player in the circle of its
// current state, or without listeners, the place becomes an indirect perception; else its listeners get the place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU811.h"
#include "game/UnkVec3Bits.h"
#include "types.h"

struct UnkDoorShieldLife_db;
UnkVec3Bits fn_71008db1d8(UnkDoorShieldLife_db* self);

struct UnkFrameTimer_l558bcc {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

struct UnkFarSettings_l558bcc {
    u8 pad_0x0[0x184];
    s32 mode;    // 0x184
    f32 radius;  // 0x188
};

struct UnkFarSource_l558bcc {
    void** vtable;
    UnkFarSettings_l558bcc* vf_0xd8() {
        return reinterpret_cast<UnkFarSettings_l558bcc* (*)(UnkFarSource_l558bcc*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkFarEntity_l558bcc {
    u8 pad_0x0[0x418];
    bool field_0x418;  // 0x418
};

struct UnkFarBlock_l558bcc {
    f32 range0;  // 0x0
    u8 pad_0x4[0x70 - 0x4];
    f32 range1;  // 0x70
    u8 pad_0x74[0xe0 - 0x74];
    f32 range2;  // 0xe0
    u8 pad_0xe4[0x150 - 0xe4];
    f32 range3;  // 0x150
    u8 pad_0x154[0x198 - 0x154];
    u32 stage;  // 0x198
    u8 pad_0x19c[0x1e0 - 0x19c];
    f32 stamp;  // 0x1e0
};

struct UnkFarSet_l558bcc {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
};

struct UnkFarAI_l558bcc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x149b0 - 0x38];
    UnkFarBlock_l558bcc block;  // 0x149b0
    u8 pad_0x14b94[0x29ee0 - 0x149b0 - sizeof(UnkFarBlock_l558bcc)];
    UnkFarSource_l558bcc* source;  // 0x29ee0
    u8 pad_0x29ee8[0x29f90 - 0x29ee8];
    UnkFarSet_l558bcc set;  // 0x29f90
};

// The circle shape built around a position.
struct UnkCircle_l558bcc : UnkLavaDropsShape_A2_b71 {
    UnkCircle_l558bcc(const UnkVec3Bits& position, f32 size) : UnkLavaDropsShape_A2_b71(&position, size) {}
};

static inline f32 ShapeSize(UnkFarAI_l558bcc* self) {
    if (fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self)))
        return self->block.range0;
    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)))
        return self->block.range3;
    if (fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(self)))
        return self->block.range1;
    if (fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self)))
        return self->block.range2;
    return 0.0f;
}

void fn_7100558bcc(UnkFarAI_l558bcc* self, UnkFarEntity_l558bcc* entity) {
    u32 stage = self->block.stage;
    if (stage != 0) {
        if (stage != 1)
            return;
        f32 now = reinterpret_cast<UnkFrameTimer_l558bcc*>(g_unk_7101d47328)->time;
        if (!(now - self->block.stamp >= 2.0f))
            return;
    }
    s32 mode = self->source->vf_0xd8()->mode;
    if (mode != 2) {
        if (mode != 1)
            return;
        if (!entity->field_0x418)
            return;
    }
    UnkVec3Bits target_pos = fn_71008db1d8(reinterpret_cast<UnkDoorShieldLife_db*>(entity));
    base::math::CVector3D o = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
    f32 distance = DistanceSq(reinterpret_cast<const base::math::CVector3D&>(target_pos), o);
    f32 radius = self->source->vf_0xd8()->radius;
    if (distance < radius * self->source->vf_0xd8()->radius) {
        UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
        fn_7100d7c990(self->owner);
        UnkActor* actor = fn_7100d7c990(self->owner);
        void* body = nullptr;
        if (actor && actor->field_0x200)
            body = fn_71010d7a6c(actor->field_0x200);
        UnkCircle_l558bcc shape(
            UnkVec3Bits(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64), ShapeSize(self));
        if (!fn_7100d57ca0(&shape, shape.body, body, nullptr, 0) && self->set.count)
            fn_710056a010(&self->set, &target_pos);
        else
            fn_7100546a30(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self), 1, reinterpret_cast<UnkActor*>(player),
                          &target_pos);
    }
}
