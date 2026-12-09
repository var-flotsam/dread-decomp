// CChozoCommanderKiStrikeAttack's unit: the update. After the base update it runs the phase at +0x58: in phase 0
// it waits for the owner's AI to be in reach of the target, then launches (phase 5) or strikes; in phase 4 it
// starts the strike animation once in range. The distance the AI may still cover goes to the owner's effect sink.
// Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CEnemyMovement.h"
#include "game/CMeleeComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;

struct UnkKiStrikeTunables_l43559c {
    u8 pad_0x0[0x104];
    f32 field_0x104;  // how long the attack waits before it strikes
    u8 pad_0x108[0x38];
    f32 field_0x140;  // the distance the strike itself covers
};
static_assert(__builtin_offsetof(UnkKiStrikeTunables_l43559c, field_0x140) == 0x140, "layout");

struct UnkKiStrike_l43559c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiStrikeTunables_l43559c* field_0x50;
    u8 pad_0x58[0x0];
    s32 phase;
    f32 timer;  // 0x5c
    bool field_0x60;
};
static_assert(__builtin_offsetof(UnkKiStrike_l43559c, phase) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkKiStrike_l43559c, field_0x60) == 0x60, "layout");

struct UnkKiStrikeAI_l43559c {
    void** vtable;
    u8 pad_0x8[0x15d1c - 0x8];
    f32 field_0x15d1c;
    f32 field_0x15d20;
    f32 field_0x15d24;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkKiStrikeAI_l43559c*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkKiStrikeAI_l43559c, field_0x15d24) == 0x15d24, "layout");

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
template <class T>
struct UnkOpt_l43559c {
    T value;
    bool has;
};

struct UnkSinkParams_l43559c {
    void** vtable;
    UnkOpt_l43559c<u32> field_0x8;
    UnkOpt_l43559c<f32> field_0x10;
    UnkOpt_l43559c<CVector3D> field_0x18;
    UnkOpt_l43559c<CVector3D> field_0x28;
    u32 kind;  // 0x38
};

// The query handed to the navigation object (vtable g_unk_7101a24b58).
struct UnkNavQuery_l43559c {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
};

struct UnkKiStrikeZone_l43559c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u8 pad_0x50[0x8];
    u8 pad_0x58[0x8];
    u8 pad_0x60_[0x0];
};

struct UnkKiStrikeZoneRaw_l43559c {
    void** vtable;
    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u8 pad_0x50[0x10];
    bool field_0x60;
    u8 pad_0x61[0xf7];
    void* field_0x158;
};
static_assert(__builtin_offsetof(UnkKiStrikeZoneRaw_l43559c, field_0x158) == 0x158, "layout");

struct UnkKiStrikeTarget_l43559c {
    u8 pad_0x0[0x2f8];
    UnkMeleeComponent* field_0x2f8;
};

void fn_710042bb44(UnkKiStrike_l43559c* self, f32 dt);

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726c7f78;
__attribute__((visibility("hidden"))) extern CVector3D g_unk_71016494f8;
__attribute__((visibility("hidden"))) extern CVector3D g_unk_7101649504;

static inline const base::math::Matrix44& Xform_l43559c(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

static inline f32 Sign_l43559c(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_710043559c(UnkKiStrike_l43559c* self, f32 dt) {
    f32 dist;
    // Declared past a goto (no lifetime markers), so each keeps its own slot.
    goto start;
    base::math::CVector2D flat;
    base::reflection::UnkReflTypeIdArg modeA, maskA, modeB, maskB, mode4, mask4;
start:
    fn_710042bb44(self, dt);
    dist = 3.4028235e38f;
    switch (self->phase) {
    case 0: {
        self->timer = self->timer + dt;
        auto* comp = static_cast<UnkKiStrikeAI_l43559c*>(self->owner->field_0x240);
        auto* ai = comp && fn_710009d50c(comp->vf_0x0(), fn_710044e708()) ? comp : nullptr;
        bool flag = self->field_0x60;
        bool ready = flag || self->timer > self->field_0x50->field_0x104;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &dist);
        dist = dist - self->field_0x50->field_0x140;
        bool launch = false;
        bool strike = false;
        if (ready) {
            if (flag)
                strike = true;
            else
                launch = true;
        } else if (!(dist > 10.0f)) {
            UnkActor* target = fn_7100d7c990(self->owner);
            if (!target) {
                launch = true;
            } else {
                CVector3D tpos = {target->field_0x44, target->field_0x54, target->field_0x64};
                if (!(ai->field_0x15d20 + 350.0f > tpos.y)) {
                    launch = true;
                } else {
                    f32 dx = tpos.x - self->owner->field_0x44;
                    f32 dy = tpos.y - self->owner->field_0x54;
                    f32 dz = tpos.z - self->owner->field_0x64;
                    f32 inv = 1.0f / (__builtin_sqrtf(dy * dy + dx * dx + dz * dz) + 0.0001f);
                    dx = dx * inv;
                    dy = dy * inv;
                    dz = dz * inv;
                    const base::math::Matrix44& m = Xform_l43559c(self->owner);
                    bool near = m.m[2] * dx + m.m[6] * dy + m.m[10] * dz > 0.7f;
                    bool inside = near;
                    if (!inside) {
                        inside = true;
                        auto* zone = reinterpret_cast<UnkKiStrikeZoneRaw_l43559c*>(
                            self->owner->field_0x2a0 ? fn_71008640a4(self->owner->field_0x2a0, &g_unk_71726c7f78) : nullptr);
                        inside = false;
                        if (zone && zone->field_0x158) {
                            if (zone->field_0x60)
                                reinterpret_cast<void (*)(void*)>(zone->vtable[0x98 / 8])(zone);
                            fn_710007b430(&flat, &tpos);
                            inside = !(flat.x < zone->min_x) && !(flat.x > zone->max_x) && !(flat.y < zone->min_y) && !(flat.y > zone->max_y);
                        }
                    }
                    if (!inside) {
                        launch = true;
                    } else {
                        auto* melee = reinterpret_cast<UnkKiStrikeTarget_l43559c*>(target)->field_0x2f8;
                        if (melee && fn_710092b604(melee)) {
                            if (Sign_l43559c(Xform_l43559c(target).m[2]) != Sign_l43559c(Xform_l43559c(self->owner).m[2]))
                                dist = 3.4028235e38f;
                            else
                                strike = true;
                        } else {
                            strike = true;
                        }
                    }
                }
            }
        }
        if (strike) {
            // This file keeps its own view of the attack until it moves onto the shared layout.
            fn_7100435da8(reinterpret_cast<CChozoCommanderKiStrikeAttack*>(self));
        } else if (launch) {
            self->phase = 5;
            void* anim = self->owner->field_0x220;
            UnkActor* target = fn_7100d7c990(self->owner);
            f32 dx = target->field_0x44 - self->owner->field_0x44;
            f32 dy = target->field_0x54 - self->owner->field_0x54;
            f32 dz = target->field_0x64 - self->owner->field_0x64;
            const base::math::Matrix44& m = Xform_l43559c(self->owner);
            if (dx * m.m[2] + dy * m.m[6] + dz * m.m[10] > 0.0f) {
                modeA.id = 0;
                maskA.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(anim, 0x684b8aa7dbfd30da, 0xf4061ff25a2163d6, &modeA, &g_action_blend_time_default, &g_anim_time_ref_start, &maskA);
            } else {
                modeB.id = 0;
                maskB.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(anim, 0x9167d6548c000956, 0xf4061ff25a2163d6, &modeB, &g_action_blend_time_default, &g_anim_time_ref_start, &maskB);
                UnkNavQuery_l43559c query;
                query.field_0x1c = 0;
                query.field_0x34 = 0;
                query.field_0x20 = 0;
                query.field_0x28 = 0;
                query.vtable = g_unk_7101a24b58 + 2;
                query.field_0x30 = 0;
                query.field_0x8 = dx > 0.0f ? g_unk_71016494f8 : g_unk_7101649504;
                query.field_0x14 = 1;
                fn_71006f4b0c(self->owner->field_0x298, &query, 1);
            }
            UnkActor* owner = self->owner;
            f32 px = owner->field_0x44;
            f32 py = owner->field_0x54;
            f32 pz = owner->field_0x64;
            f32 step = self->field_0x50->field_0x140;
            CVector3D pos = {px + step * Sign_l43559c(Xform_l43559c(owner).m[2]), py + 0.0f, pz + 0.0f};
            owner->vf_0xd0(reinterpret_cast<const base::math::Vector3*>(&pos), true);
        }
        break;
    }
    case 4: {
        f32 tolerance = fn_7100977b90(fn_7100d7c990(self->owner)->field_0x1f8).radius * 0.5f + 5.0f;
        auto* comp = static_cast<UnkKiStrikeAI_l43559c*>(self->owner->field_0x240);
        auto* ai = comp && fn_710009d50c(comp->vf_0x0(), fn_710044e708()) ? comp : nullptr;
        f32 gap = Xform_l43559c(self->owner).m[2] > 0.0f ? ai->field_0x15d24 : ai->field_0x15d1c;
        if (!(__builtin_fabsf(gap - fn_7100d7c990(self->owner)->field_0x44) > tolerance)) {
            void* anim = fn_7100d7c990(self->owner)->field_0x220;
            mode4.id = 0;
            mask4.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(anim, 0x65447d710ba06d77, 0xf4061ff25a2163d6, &mode4, &g_action_blend_time_default, &g_anim_time_ref_start, &mask4);
            self->phase = 3;
        }
        break;
    }
    case 1:
    case 2:
        // This file keeps its own view of the attack until it moves onto the shared layout.
        fn_7100436004(reinterpret_cast<CChozoCommanderKiStrikeAttack*>(self));
        break;
    default:
        break;
    }
    if (self->phase != 0)
        dist = 3.4028235e38f;
    if (UnkEffectSink* sink = static_cast<UnkEffectSink*>(self->owner->field_0x218)) {
        UnkSinkParams_l43559c params;
        params.vtable = g_unk_7101a24b80 + 2;
        params.field_0x8.has = false;
        params.field_0x10.value = dist;
        params.field_0x10.has = true;
        params.kind = 0;
        __builtin_memset(&params.field_0x18, 0, 13);
        __builtin_memset(&params.field_0x28, 0, 13);
        fn_71010c7e6c(sink, &params, 0);
    }
}
