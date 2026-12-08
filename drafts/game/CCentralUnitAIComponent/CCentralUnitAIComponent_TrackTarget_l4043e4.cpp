// CCentralUnitAIComponent unit: steers the two look-at controls of the owner's character class toward the
// target actor at a limited speed, or snaps them to model reference points while the track says so.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU399.h"
#include "game/animtree/CLookAtPosControl.h"
#include "types.h"

using base::reflection::CClass;

struct UnkLookAt_l4043e4 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkLookAt_l4043e4*)>(vtable[0])(this); }
    void vf_0x78() { reinterpret_cast<void (*)(UnkLookAt_l4043e4*)>(vtable[15])(this); }
    void vf_0x80() { reinterpret_cast<void (*)(UnkLookAt_l4043e4*)>(vtable[16])(this); }
    UnkLookAtPosControl_b69* PosControl() { return reinterpret_cast<UnkLookAtPosControl_b69*>(this); }
};

struct UnkCharClass_l4043e4 {
    u8 pad_0x0[0x40];
    void* field_0x40;  // the registry of the animation controls
};

struct UnkCentralUnitAI_l4043e4 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x10d8];
    f32 field_0x1110;
    u8 pad_0x1114[0x135e8];
    base::math::CVector3D lookPos[2];  // 0x146fc
};
static_assert(__builtin_offsetof(UnkCentralUnitAI_l4043e4, field_0x1110) == 0x1110, "layout");
static_assert(__builtin_offsetof(UnkCentralUnitAI_l4043e4, lookPos) == 0x146fc, "layout");

const CClass* fn_7100c54948();  // CCharClassTrackTargetTrack::refl_GetClass
char* fn_71002e288c(char* p0, char* p1);

extern __attribute__((visibility("hidden"))) char g_unk_71726c40d8[];
extern __attribute__((visibility("hidden"))) char g_unk_71726c40e0[];
extern const u64 g_unk_71016493e8;
extern const u64 g_unk_71016493f0;

// Moves `cur` by `step` toward `target` without passing it.
inline f32 MoveToward(f32 cur, f32 target, f32 step) {
    if (cur < target) {
        f32 v = step + cur;
        return v > target ? target : v;
    }
    f32 v = cur - step;
    return v < target ? target : v;
}

// The same for the height, tested from the target's side.
inline f32 MoveTowardY(f32 cur, f32 target, f32 step) {
    if (target > cur) {
        f32 v = step + cur;
        return target < v ? target : v;
    }
    f32 v = cur - step;
    return target > v ? target : v;
}

static inline UnkLookAt_l4043e4* FindLookAt(UnkCharClass_l4043e4* charClass, const char* key) {
    UnkLookAt_l4043e4* control = reinterpret_cast<UnkLookAt_l4043e4*>(fn_71002d57ac(charClass->field_0x40, key));
    if (control && fn_710009d50c(control->vf_0x0(), fn_71002e6474()))
        return control;
    return nullptr;
}

void fn_71004043e4(UnkCentralUnitAI_l4043e4* self, f32 dt) {
    UnkCharClass_l4043e4* charClass = static_cast<UnkCharClass_l4043e4*>(self->actor->field_0x220);
    UnkActor* target = fn_7100d7c990(self->actor);
    if (!charClass || !target)
        return;

    base::math::CVector3D aim = {target->field_0x44, target->field_0x54 - 30.0f, target->field_0x64};
    f32 targetX = aim.x;
    f32 targetY = aim.y;
    bool snap = fn_710117b348(static_cast<UnkAnimationComponent*>(self->actor->field_0x220), fn_7100c54948());
    f32 blend = self->field_0x1110;
    // Snap to the reference points while the track asks for it or the blend is low.
    auto snapNow = [&] { return snap | (blend <= 0.5f); };

    if (UnkLookAt_l4043e4* control = FindLookAt(charClass, g_unk_71726c40d8)) {
        base::math::CVector3D& pos = self->lookPos[0];
        if (snapNow()) {
            base::math::Matrix44 m;
            for (s32 i = 0; i < 16; i++)
                m.m[i] = 0.0f;
            m.m[15] = 1.0f;
            m.m[10] = 1.0f;
            m.m[5] = 1.0f;
            m.m[0] = 1.0f;
            fn_71011735e8(static_cast<UnkEntity*>(self->actor->field_0x228), &g_unk_71016493e8, &m, 0);
            pos.x = m.m[3] + m.m[0] * 2500.0f;
            pos.y = m.m[7] + m.m[4] * 2500.0f;
            pos.z = m.m[11] + m.m[8] * 2500.0f;
            control->vf_0x80();
        } else {
            pos.x = MoveToward(pos.x, targetX, dt * 750.0f);
            pos.y = MoveTowardY(pos.y, targetY, dt * 375.0f);
            pos.z = 2500.0f;
            CLookAtPosControl_SetTargetPos(control->PosControl(), pos, -1.0f);
            fn_71002e288c(reinterpret_cast<char*>(control), reinterpret_cast<char*>(0x5271138e78b344bfULL));
            control->vf_0x78();
        }
    }

    if (UnkLookAt_l4043e4* control = FindLookAt(charClass, g_unk_71726c40e0)) {
        base::math::CVector3D& pos = self->lookPos[1];
        if (snapNow()) {
            base::math::Matrix44 m;
            for (s32 i = 0; i < 16; i++)
                m.m[i] = 0.0f;
            m.m[15] = 1.0f;
            m.m[10] = 1.0f;
            m.m[5] = 1.0f;
            m.m[0] = 1.0f;
            fn_71011735e8(static_cast<UnkEntity*>(self->actor->field_0x228), &g_unk_71016493f0, &m, 0);
            pos.x = m.m[3] + m.m[0] * 1000.0f;
            pos.y = m.m[7] + m.m[4] * 1000.0f;
            pos.z = m.m[11] + m.m[8] * 1000.0f;
            control->vf_0x80();
        } else {
            f32 step = dt * 800.0f;
            pos.x = MoveToward(pos.x, targetX, step);
            pos.y = MoveTowardY(pos.y, targetY, step);
            pos.z = 1000.0f;
            CLookAtPosControl_SetTargetPos(control->PosControl(), pos, -1.0f);
            fn_71002e288c(reinterpret_cast<char*>(control), reinterpret_cast<char*>(0x77fa6b396db6b9acULL));
            control->vf_0x78();
        }
    }
}
