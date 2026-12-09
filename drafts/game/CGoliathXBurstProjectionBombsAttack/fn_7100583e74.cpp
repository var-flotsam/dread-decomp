// CGoliathXBurstProjectionBombsAttack's unit (tools/tu_map.py): the attack's start. Drops the handles it holds,
// then, by how far the owner stands from the middle of the AI's range, walks it to a point beside it, or sends one
// of three animation requests; finally hooks fn_71005865c4 up to the owner's animation (+0x220). Names and layouts
// are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CGoliathXBurstProjectionBombsAttack.h"
#include "game/UnkAttack.h"
#include "game/UnkShakernautId.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkAttackBase;
extern u64 g_unk_7101649fc0;
extern void* g_unk_7101a25b60[];
const base::reflection::CClass* fn_7100701c54();  // CAIGotoPointNavigationState::SPointTarget::refl_GetClass
void fn_71005865c0();
void fn_71005865c4();

struct UnkGoliathXAnimName_l583e74 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkGoliathXAI_l583e74 : ReflectedObject {
    u8 pad_0x8[0x14c68];
    f32 range_min;  // 0x14c70
    u8 pad_0x14c74[4];
    f32 range_max;  // 0x14c78
};
static_assert(__builtin_offsetof(UnkGoliathXAI_l583e74, range_min) == 0x14c70, "layout");

// The owner's transform: its matrix comes from fn_710002614c, its position x is at +0xc.
struct UnkGoliathXXform_l583e74 {
    u8 pad_0x0[0xc];
    f32 x;  // 0x44 in the owner
    u8 pad_0x10[0xc];
    u32 field_0x1c;  // 0x54 in the owner
};

struct UnkGoliathXActor_l583e74 {
    u8 pad_0x0[0x38];
    UnkGoliathXXform_l583e74 xform;  // 0x38
    u8 pad_0x58[0x1c8];
    void* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
    u8 pad_0x2a0[0x48];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkGoliathXActor_l583e74, timeline) == 0x2e8, "layout");

// A direction that may be unset: three floats and a flag, cleared as 13 bytes.
struct UnkOptDir_l583e74 {
    f32 x, y, z;
    bool set;
    void Clear() { __builtin_memset(this, 0, 13); }
};

// The point the navigation walks to (CAIGotoPointNavigationState::SPointTarget).
struct UnkPointTarget_l583e74 {
    void** vtable;
    f32 x;
    u32 field_0xc;
    u32 field_0x10;
};

// The parameter block with the vtable g_unk_7101a25b38: a direction, a callback and a reflected target.
struct UnkGotoParams_l583e74 {
    void** vtable;
    UnkOptDir_l583e74 dir;
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* context;
    void (*callback)();
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;
    f32 field_0x38;
    u8 field_0x3c;
    u8 pad_0x3d;
    u8 field_0x3e;
    u8 field_0x3f;
    u8 field_0x40;
    u8 pad_0x41[7];
    void* field_0x48[2];
    u8 field_0x58;
    u8 pad_0x59[0xf];
    u8 field_0x68;
    u8 pad_0x69;
    u8 field_0x6a;
    u8 pad_0x6b[5];
    base::reflection::UnkReflValue target;  // 0x70
    u8 field_0x88;

    UnkGotoParams_l583e74() {
        field_0x1c = 0;
        context = nullptr;
        callback = nullptr;
        field_0x30 = 0;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = 0;
        field_0x3e = 0;
        field_0x40 = 0;
        field_0x68 = 0;
        field_0x6a = 0;
        dir.Clear();
        target.data = nullptr;
        target.type = nullptr;
        field_0x58 = 0;
        field_0x48[0] = nullptr;
        field_0x48[1] = nullptr;
        field_0x88 = 0;
        kind = 1;
        target.kind = 2;
        target.by_reference = 1;
    }
    ~UnkGotoParams_l583e74() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }
};

struct UnkGoliathXLink_l583e74 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkGoliathXBombsAttack_l583e74 {
    u8 pad_0x0[0x8];
    UnkGoliathXActor_l583e74* owner;
    u8 pad_0x10[0x4];
    u8 field_0x14;
    u8 pad_0x15[0x1b];
    f32 offset_same;  // 0x30
    f32 offset_other;  // 0x34
    WeakHandle** handles;  // 0x38
    u32 handle_count;  // 0x40
    u8 pad_0x44[0x1c];
    u32 field_0x60;
    u8 pad_0x64[0xc];
    UnkGoliathXLink_l583e74 link;  // 0x70
    UnkWeakRef handle;  // 0x88
};

void fn_7100584590(UnkGoliathXBombsAttack_l583e74* self);

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_7100583e74(UnkGoliathXBombsAttack_l583e74* self) {
    // Declared past a goto (no lifetime markers), so each keeps its own slot.
    goto start;
    base::reflection::UnkReflTypeIdArg near_mode;
    base::reflection::UnkReflTypeIdArg near_mask;
    base::reflection::UnkReflTypeIdArg far_mode;
    base::reflection::UnkReflTypeIdArg far_mask;
    base::reflection::UnkReflTypeIdArg back_mode;
    base::reflection::UnkReflTypeIdArg back_mask;
    UnkShakernautId_b53 id;
start:
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    for (u64 i = 0; i < self->handle_count; ++i) {
        if (WeakHandle* h = self->handles[i]) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    self->handle_count = 0;
    self->field_0x60 = 0;
    self->field_0x14 = 0;

    ReflectedObject* object = self->owner->ai;
    UnkGoliathXAI_l583e74* ai = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100587ee4())
                                    ? static_cast<UnkGoliathXAI_l583e74*>(object)
                                    : nullptr;
    void* animation = self->owner->animation;
    if (ai && animation) {
        if (UnkTimelineComponent* timeline = self->owner->timeline) {
            {
                u32 all = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_7101649fc0, &all, false, -1.0f);
            }
            f32 middle = ai->range_min + (ai->range_max - ai->range_min) * 0.5f;
            UnkGoliathXActor_l583e74* owner = self->owner;
            f32 delta = middle - owner->xform.x;
            f32 distance = __builtin_fabsf(middle - owner->xform.x);
            if (distance > 250.0f) {
                u32 field_0x54 = owner->xform.field_0x1c;
                f32 side = Sign(delta);
                const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&owner->xform));
                f32 facing = Sign(m.m[2]);
                f32 offset = side == facing ? self->offset_same : self->offset_other;
                owner = self->owner;
                f32 x = owner->xform.x;
                self->field_0x14 = 1;
                if (void* navigation = owner->navigation) {
                    f32 goal = middle - offset * facing;
                    if (side != (f32)Sign(goal - x))
                        goal = x + side * 20.0f;
                    UnkGotoParams_l583e74 params;
                    const base::math::Matrix44& n = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&owner->xform));
                    params.dir.x = n.m[2];
                    params.dir.y = n.m[6];
                    params.dir.z = n.m[10];
                    params.dir.set = true;
                    params.field_0x38 = 20.0f;
                    params.field_0x3c = 1;
                    params.field_0x3f = 0;
                    params.field_0x40 = 1;
                    UnkPointTarget_l583e74 point;
                    point.vtable = g_unk_7101a25b60 + 2;
                    point.x = goal;
                    point.field_0xc = field_0x54;
                    point.field_0x10 = 0;
                    params.field_0x88 = 1;
                    base::reflection::UnkReflValue* v = &params.target;
                    const base::reflection::CType* t = fn_7100701c54();
                    const base::reflection::CType* cur = reinterpret_cast<const base::reflection::CType*>(v->type);
                    if (cur && v->by_reference == 0 &&
                        (cur == t ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(t) + 0x48) != nullptr
                                  : fn_710009d52c(t, cur))) {
                        fn_71000a1cc8(v, t, &point);
                    } else {
                        fn_71000a1c60(v);
                        fn_71000a18d4(v, t, &point, false);
                    }
                    params.context = self;
                    params.callback = fn_71005865c0;
                    params.field_0x30 = 1;
                    fn_71006f4b0c(navigation, &params, 1);
                }
            } else {
                if (distance > 150.0f) {
                    f32 side = Sign(delta);
                    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&owner->xform));
                    if (side == (f32)Sign(m.m[2])) {
                        u64 hash = reinterpret_cast<UnkGoliathXAnimName_l583e74*>(g_unk_71726e55b8)->hash;
                        far_mode.id = 1;
                        far_mask.id = base::global::timeline::AllLayers().bits;
                        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &far_mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start, &far_mask);
                    } else {
                        u64 hash = reinterpret_cast<UnkGoliathXAnimName_l583e74*>(g_unk_71726e55c0)->hash;
                        back_mode.id = 1;
                        back_mask.id = base::global::timeline::AllLayers().bits;
                        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &back_mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start, &back_mask);
                    }
                } else {
                    near_mode.id = 1;
                    near_mask.id = base::global::timeline::AllLayers().bits;
                    CAnimationComponent_SendActionToTrack(animation, 0x800830e9bd22c437, 0xf4061ff25a2163d6, &near_mode,
                                                          &g_action_blend_time_default, &g_anim_time_ref_start, &near_mask);
                }
                fn_7100584590(self);
            }
        }
    }

    id.value = 0x40;
    fn_7101178564(static_cast<UnkShakernautCtrl_b53*>(animation), &id, true, true);

    UnkGoliathXLink_l583e74* link = &self->link;
    link->context = self;
    link->callback = fn_71005865c4;
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
    if (UnkWeakTarget* track = static_cast<UnkWeakTarget*>(animation)) {
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
}
