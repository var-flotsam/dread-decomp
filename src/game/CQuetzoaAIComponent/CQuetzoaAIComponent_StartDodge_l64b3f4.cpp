// CQuetzoaAIComponent's unit (tools/tu_map.py unit 973): starts a dodge. Picks a side (the other one when the
// first is blocked and the target is close), sends the matching animation, and when it was taken faces the owner
// along its x axis, listens to the animation and sets "bIsDodging".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CQuetzoaAIComponent.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

// Called back through the link while it is hooked to the animation.
void fn_710064bea0();

// A listener link: its owner and the callback.
struct UnkDodgeLink_l64b3f4 {
    u8 pad_0x0[0x8];
    void* owner;
    void (*callback)();
};

struct UnkDodge_l64b3f4 {
    bool started;
    u8 pad_0x1[3];
    f32 near_reach;  // 0x4
    f32 far_reach;   // 0x8
    u8 pad_0xc[0xc];
    UnkDodgeLink_l64b3f4 link;  // 0x18
    UnkWeakRef animation;       // 0x30: what the link is hooked to
};

struct UnkQuetzoaAI_l64b3f4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1228];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1260[0x14ae8 - 0x1260 - sizeof(CBlackboard)];
    UnkDodge_l64b3f4 dodge;  // 0x14ae8
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64b3f4, dodge) == 0x14ae8, "UnkQuetzoaAI_l64b3f4");

struct UnkQuetzoaAI_l64b884;
bool CQuetzoaAIComponent_SweepCollidesAlongDelta(UnkQuetzoaAI_l64b884* self, const CVector3D* delta);

// Whether something is in the way of the owner over `delta`.
static inline bool IsBlocked(UnkQuetzoaAI_l64b3f4* self, const CVector3D& delta) {
    return CQuetzoaAIComponent_SweepCollidesAlongDelta(reinterpret_cast<UnkQuetzoaAI_l64b884*>(self), &delta);
}

static inline f32 Sign(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

// The sign of the owner's facing: the x of its matrix's third column.
static inline f32 Facing(UnkActor* owner) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
    return Sign(m.m[2]);
}

// vtable slot 0xd8: turns the actor to `angles`.
static inline void SetAngles(UnkActor* actor, const base::math::Vector3& angles, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, &angles, flag);
}

// The rotation that faces `dir`; fn_710007a7f0 reads it in place (UnkTU54.h declares it by value).
static inline base::math::Vector3 Angles(const base::math::Vector3& dir) {
    return reinterpret_cast<base::math::Vector3 (*)(const base::math::Vector3&)>(fn_710007a7f0)(dir);
}

static inline ActionBlendTime BlendInSeconds(f32 seconds) {
    return ActionBlendTime{kNoBoneMask, {seconds, kAnimTimeSeconds}};
}

// Stops listening to the animation the reference points at, and drops the reference.
static inline void Unhook(UnkDodge_l64b3f4* dodge, UnkDodgeLink_l64b3f4* link) {
    if (WeakHandle* handle = dodge->animation.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&dodge->animation.handle);
    }
}

// Listens to the owner's animation in place of the one before.
static inline void Hook(UnkQuetzoaAI_l64b3f4* self, UnkDodge_l64b3f4* dodge) {
    UnkDodgeLink_l64b3f4* link = &dodge->link;
    link->owner = self;
    link->callback = &fn_710064bea0;
    UnkWeakTarget* target = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    Unhook(dodge, link);
    if (target) {
        fn_7100316018(target, &dodge->animation);
        fn_710117b3e8(dodge->animation.handle ? dodge->animation.handle->target : nullptr, link);
    }
}

// Stores `value` under `name` in the blackboard's section `key`, unless the blackboard is locked.
static inline void StoreBool(CBlackboard* blackboard, const CStrId& key, CStrId& name, bool& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, key)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &value;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&name), &v);
        }
    }
}

bool fn_710064b3f4(UnkQuetzoaAI_l64b3f4* self) {
    UnkDodge_l64b3f4* dodge = &self->dodge;
    if (void* animation = self->owner->field_0x220) {
        f32 facing = Facing(self->owner);
        f32 dx = self->owner->field_0x44 - fn_7100d7c990(self->owner)->field_0x44;
        f32 side = Sign(dx);
        CVector3D offset;
        offset.x = (side == facing ? dodge->near_reach : dodge->far_reach) * facing;
        offset.y = 0.0f;
        offset.z = 0.0f;
        bool clear = true;
        if (IsBlocked(self, offset)) {
            clear = false;
            if (__builtin_fabsf(dx) < 200.0f) {
                // The target is close: try the other side.
                side = -side;
                offset.x = (facing == side ? dodge->near_reach : dodge->far_reach) * facing;
                clear = !IsBlocked(self, offset);
            }
        }
        if (clear) {
            if (side == facing)
                dodge->started = UnkSendAction(animation, 0x809cf8f8ffb0ef84, 0xf4061ff25a2163d6, 0, BlendInSeconds(0.06f),
                                               g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
            else
                dodge->started = UnkSendAction(animation, 0xa8e3580f3384f703, 0xf4061ff25a2163d6, 0, BlendInSeconds(0.06f),
                                               g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
            if (dodge->started) {
                UnkActor* owner = self->owner;
                SetAngles(owner, Angles(base::math::Vector3(Facing(owner), 0.0f, 0.0f)), true);
                Hook(self, dodge);

                CBlackboard* blackboard = &self->blackboard;
                CStrId name("bIsDodging", true);
                bool value = true;
                StoreBool(blackboard, g_unk_71726b7cb8, name, value);
            }
        }
    }
    return dodge->started;
}
