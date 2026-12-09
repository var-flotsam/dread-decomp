// CShelmitPlasmaRayAttack's unit (tools/tu_map.py): fn_71006b3904 starts the attack. After the base start
// it hooks the attack's link to the owner's character class, resets the ray's state and caches the owner's pose;
// with the Shelmit AI present it then picks the first state (1, 2, 7 or 8) from the AI's mode and the target's
// side, sending the matching action to the class. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CShelmitAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkEffectSink;
struct UnkPlasmaRayAttack_ovb0126;
struct UnkPlasmaRayNav_ovb0126;
void fn_71006b430c(UnkPlasmaRayAttack_ovb0126* self);
void CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(UnkPlasmaRayNav_ovb0126* self, bool flag);
struct UnkPlasmaRayAttack_l6b3904;
void fn_71006b6db0(UnkPlasmaRayAttack_l6b3904* self);
struct UnkPlasmaRayKey_l6b3904 {
    u8 bytes[12];
};
extern const UnkPlasmaRayKey_l6b3904 g_unk_710164a6d0 __attribute__((visibility("hidden")));
extern const UnkPlasmaRayKey_l6b3904 g_unk_710164a6dc __attribute__((visibility("hidden")));

struct UnkPlasmaRayKind3_l6b3904 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkPlasmaRayKey3_l6b3904 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
};

struct UnkPlasmaRayAi_l6b3904 {
    u8 pad_0x0[0x14784];
    s32 mode;  // 0x14784
    u8 pad_0x14788[0xc];
    f32 field_0x14790;
};

struct UnkPlasmaRayOwner_l6b3904 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkEffectSink* sink;  // 0x218
    void* track;          // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

struct UnkPlasmaRayLink_l6b3904 {
    u8 pad_0x0[8];
    UnkPlasmaRayAttack_l6b3904* object;
    void (*fn)(UnkPlasmaRayAttack_l6b3904*);
};

struct UnkPlasmaRayAttack_l6b3904 {
    u8 pad_0x0[0x8];
    UnkPlasmaRayOwner_l6b3904* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;  // 0x30
    u8 pad_0x34[4];
    UnkPlasmaRayLink_l6b3904 link;  // 0x38
    WeakHandle* handle;          // 0x50
    u64 field_0x58;
    u64 field_0x60[2];
    u8 field_0x70;
    u8 field_0x71;
    u8 field_0x72;
    u8 pad_0x73;
    f32 field_0x74;
    base::math::Vector3 pos;     // 0x78
    base::math::Vector3 up;      // 0x84
    base::math::Vector3 angle;   // 0x90
    u8 pad_0x9c[0xc];
    f32 field_0xa8;
};
static_assert(__builtin_offsetof(UnkPlasmaRayAttack_l6b3904, field_0xa8) == 0xa8, "layout");
static_assert(__builtin_offsetof(UnkPlasmaRayAttack_l6b3904, pos) == 0x78, "layout");

static inline void SendKind3(UnkEffectSink* sink) {
    UnkPlasmaRayKind3_l6b3904 p;
    p.field_0xc = 0;
    p.field_0x14 = 0;
    __builtin_memset(p.field_0x18, 0, 13);
    __builtin_memset(p.field_0x28, 0, 13);
    p.vtable = g_unk_7101a2e208 + 2;
    p.field_0x3d = 0;
    p.field_0x38 = 3;
    fn_71010c7e6c(sink, &p, 1);
}

void fn_71006b3904(UnkPlasmaRayAttack_l6b3904* self) {
    // Declared past a goto (no lifetime markers), so each keeps its own slot.
    goto start;
    base::reflection::UnkReflTypeIdArg mode1, mask1, mode2, mask2, mode3, mask3, mode4, mask4, mode5, mask5;
start:
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    UnkPlasmaRayOwner_l6b3904* owner = self->owner;
    void* track = nullptr;
    UnkPlasmaRayAi_l6b3904* shelmit = nullptr;
    if (owner) {
        track = owner->track;
        if (ReflectedObject* ai = owner->ai) {
            if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006b98c0()))
                shelmit = reinterpret_cast<UnkPlasmaRayAi_l6b3904*>(ai);
        }
    }
    UnkEffectSink* sink = nullptr;
    void* navigation = nullptr;
    UnkActor* target = nullptr;
    owner = self->owner;
    if (owner) {
        sink = owner->sink;
        navigation = owner->navigation;
        target = fn_7100d7c990(reinterpret_cast<UnkActor*>(owner));
    }
    self->state = 0;
    bool hooked = false;
    if (track) {
        self->link.object = self;
        self->link.fn = fn_71006b6db0;
        if (WeakHandle* handle = self->handle) {
            if (UnkWeakTarget* t = handle->target)
                fn_710117b3f0(t, &self->link);
            if (WeakHandle* p = self->handle) {
                if (--p->ref_count == 0)
                    p->vf_0x10();
                self->handle = nullptr;
            }
        }
        fn_7100316018(static_cast<UnkWeakTarget*>(track), reinterpret_cast<UnkWeakRef*>(&self->handle));
        WeakHandle* h = self->handle;
        fn_710117b3e8(h ? h->target : nullptr, &self->link);
        hooked = true;
    }
    self->field_0x74 = -1.0f;
    self->field_0xa8 = -1.0f;
    owner = self->owner;
    self->field_0x58 = 0;
    self->field_0x60[0] = 0;
    self->field_0x60[1] = 0;
    self->field_0x70 = 0;
    self->field_0x71 = 0;
    self->field_0x72 = 0;
    const base::math::Matrix44& m = owner->xform.GetMatrix();
    self->up.x = m.m[1];
    self->up.y = m.m[5];
    self->up.z = m.m[9];
    owner = self->owner;
    self->angle = owner->xform.GetAngle();
    self->pos = owner->xform.GetTranslation();
    if (!hooked || !shelmit)
        return;
    s32 result = fn_71006bc178(reinterpret_cast<UnkShelmitAI_sis*>(shelmit));
    if (result == 1) {
        fn_71006b430c(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self));
        if (shelmit->mode == 1) {
            mode1.id = 1;
            mask1.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(track, 0x058e983ee43b033a, 0xf4061ff25a2163d6, &mode1, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask1);
            self->state = 7;
        } else {
            self->state = 8;
        }
        if (sink)
            SendKind3(sink);
        return;
    }
    if (result != 0)
        return;
    u32 next;
    if (shelmit->field_0x14790 > 0.001f) {
        next = 1;
    } else {
        bool b;
        bool behind = false;
        if (target) {
            owner = self->owner;
            f32 dx = target->field_0x44 - owner->xform.m[0][3];
            f32 dy = target->field_0x54 - owner->xform.m[1][3];
            f32 dz = target->field_0x64 - owner->xform.m[2][3];
            const base::math::Matrix44& fm = owner->xform.GetMatrix();
            f32 d = dx * fm.m[2] + dy * fm.m[6] + dz * fm.m[10];
            b = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(track), 0xc);
            behind = d < 0.0f;
        } else {
            b = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(track), 0xc);
        }
        if (behind) {
            bool sent;
            if (b) {
                mode2.id = 1;
                mask2.id = base::global::timeline::AllLayers().bits;
                sent = CAnimationComponent_SendActionToTrack(track, 0xc090e2f0ad5a2b0b, 0xf4061ff25a2163d6, &mode2,
                                                             &g_action_blend_time_default, &g_anim_time_ref_start, &mask2);
            } else {
                mode3.id = 1;
                mask3.id = base::global::timeline::AllLayers().bits;
                sent = CAnimationComponent_SendActionToTrack(track, 0xa1f5d7a15920f615, 0xf4061ff25a2163d6, &mode3,
                                                             &g_action_blend_time_default, &g_anim_time_ref_start, &mask3);
            }
            if (sent) {
                const base::math::Matrix44& m2 = self->owner->xform.GetMatrix();
                const UnkPlasmaRayKey_l6b3904* key = m2.m[2] >= 0.0f ? &g_unk_710164a6d0 : &g_unk_710164a6dc;
                u32 k0 = reinterpret_cast<const u32*>(key)[0];
                u32 k1 = reinterpret_cast<const u32*>(key)[1];
                u32 k2 = reinterpret_cast<const u32*>(key)[2];
                if (navigation) {
                    UnkParams params;
                    __builtin_memset(params.field_0x8, 0, 13);
                    params.field_0x30 = 0;
                    __builtin_memset(params.field_0x20, 0, 16);
                    params.vtable = g_unk_7101a24b58 + 2;
                    params.field_0x34 = 0;
                    params.field_0x18 = 0;
                    params.field_0x1c = 0;
                    u32* v = reinterpret_cast<u32*>(params.field_0x8);
                    v[0] = k0;
                    v[1] = k1;
                    v[2] = k2;
                    params.field_0x8[12] = 1;
                    fn_71006f4b0c(navigation, &params, 0);
                }
                if (sink) {
                    UnkPlasmaRayKey3_l6b3904 p;
                    p.field_0xc = 0;
                    p.field_0x14 = 0;
                    __builtin_memset(p.field_0x28, 0, 13);
                    p.vtable = g_unk_7101a24b80 + 2;
                    p.field_0x38 = 0;
                    u32* v = reinterpret_cast<u32*>(p.field_0x18);
                    v[0] = k0;
                    v[1] = k1;
                    v[2] = k2;
                    p.field_0x18[12] = 1;
                    fn_71010c7e6c(sink, &p, 0);
                }
            }
        } else if (b) {
            mode4.id = 1;
            mask4.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(track, 0x1e8ad946c277aa2d, 0xf4061ff25a2163d6, &mode4, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask4);
        } else {
            mode5.id = 1;
            mask5.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(track, 0xdabca2e24e94e2c3, 0xf4061ff25a2163d6, &mode5, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask5);
        }
        next = 2;
    }
    self->state = next;
    CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(reinterpret_cast<UnkPlasmaRayNav_ovb0126*>(self), true);
    fn_710117662c(static_cast<UnkActorTarget*>(track), 8, 1, true, false, -1.0f);
}
