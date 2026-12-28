// CTakumakuDashAttack's unit: strikes once in the dash. With the target alive and room ahead, tests the collider
// picked by where the target stands against the target's collision and, when it hits, plays the action that fits
// the room and the running track. Whether it was played.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CLifeComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "reflected/CCharClassTakumakuChargeTrack.h"
#include "types.h"

using base::global::CStrId;
using base::global::timeline::AllLayers;

struct UnkTakumakuDash_ovb0135;
struct UnkTakumakuAI_b66a4;
struct UnkShape;
struct UnkMtx44;
struct UnkCollisionContainer_l864e34;

// An animation id by its hash.
struct UnkTakumakuId_ovb0135 {
    u64 value;
};

// The AI component's colliders and actions.
const CStrId* fn_71006d3ef0(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3efc(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3f08(UnkTakumakuAI_ovb0135* ai);
u32 fn_71006d3f14(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3e8c(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3e98(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3f1c(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3f28(UnkTakumakuAI_ovb0135* ai);
const UnkTakumakuId_ovb0135* fn_71006d3f34(UnkTakumakuAI_ovb0135* ai);
// Two lengths: with less room than both the short action is played.
f32 fn_71006d3f40(UnkTakumakuAI_ovb0135* ai);
f32 fn_71006d3ed4(UnkTakumakuAI_ovb0135* ai);
// Whether the target is above.
bool fn_71006d57f8(UnkTakumakuAI_b66a4* self);

// Whether the shape overlaps something in the container.
bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags);

struct UnkTakumakuCollider_l6cf018 {
    void** vtable;
    u8 pad_0x8[0x62];
    bool enabled;  // 0x6a
    u8 pad_0x6b[0xed];
    UnkShape* shape;  // 0x158

    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkTakumakuCollider_l6cf018*)>(vtable[0x58 / 8])(this); }
    const UnkMtx44* GetTransform() {
        return reinterpret_cast<const UnkMtx44* (*)(UnkTakumakuCollider_l6cf018*)>(vtable[0x70 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkTakumakuCollider_l6cf018, shape) == 0x158, "layout");

struct UnkTakumakuStrike_l6cf018 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkTakumakuAI_ovb0135* ai;  // 0x30
    s32 state;                  // 0x38
    u8 pad_0x3c[0x38];
    bool struck;     // 0x74
    bool ended;      // 0x75
    bool must_stop;  // 0x76
};
static_assert(__builtin_offsetof(UnkTakumakuStrike_l6cf018, must_stop) == 0x76, "layout");

static inline UnkAnimationComponent* GetAnimation(UnkActor* actor) {
    return static_cast<UnkAnimationComponent*>(actor->field_0x220);
}

static inline UnkCollisionContainer* GetCollision(UnkActor* actor) {
    return actor->field_0x2a0;
}

static inline CLifeComponent* GetLife(UnkActor* actor) {
    return actor->field_0x1c0;
}

// Whether there is a room (negative when unknown) and it is less than `limit`.
static inline bool IsWithin(f32 room, f32 limit) {
    return room < limit && room > -0.001f;
}

// Whether the owner's collider `id` overlaps the target's collision.
static inline bool Hits(UnkTakumakuStrike_l6cf018* self, UnkCollisionContainer* own, const CStrId& id,
                        UnkCollisionContainer* target) {
    if (!own)
        return false;
    auto* collider = reinterpret_cast<UnkTakumakuCollider_l6cf018*>(fn_71008640a4(own, &id));
    if (!collider)
        return false;
    UnkShape* shape = collider->shape;
    if (!shape || !collider->enabled || !collider->vf_0x58())
        return false;
    return fn_7100864e34(reinterpret_cast<UnkCollisionContainer_l864e34*>(target), fn_71006d3f14(self->ai), shape,
                         collider->GetTransform(), nullptr, 0);
}

// Picks the strike's action by the room ahead and the running track. False without an animation or an AI.
static inline bool PickAction(UnkTakumakuStrike_l6cf018* self, UnkTakumakuAI_ovb0135* ai,
                              UnkAnimationComponent* animation, const f32& room, bool turning, u64& action) {
    if (!animation || !ai)
        return false;
    f32 length = fn_71006d3f40(ai);
    length = length + fn_71006d3ed4(self->ai);
    if (room > -0.001f && room < length) {
        action = fn_71006d3f34(self->ai)->value;
    } else if (fn_710117b348(animation, CCharClassTakumakuChargeTrack::refl_GetClass())) {
        action = (turning ? fn_71006d3e8c(self->ai) : fn_71006d3f1c(self->ai))->data->Key();
    } else {
        action = (turning ? fn_71006d3e98(self->ai) : fn_71006d3f28(self->ai))->data->Key();
    }
    return true;
}

bool fn_71006cf018(UnkTakumakuDash_ovb0135* attack, bool any_target, bool turning) {
    UnkTakumakuStrike_l6cf018* self = reinterpret_cast<UnkTakumakuStrike_l6cf018*>(attack);
    UnkAnimationComponent* animation = self->owner ? GetAnimation(self->owner) : nullptr;
    UnkCollisionContainer* collision = self->owner ? GetCollision(self->owner) : nullptr;
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    UnkCollisionContainer* target_collision = target ? GetCollision(target) : nullptr;
    CLifeComponent* life = target ? GetLife(target) : nullptr;

    bool ready = self->state >= 2 && self->state <= 4 && !self->struck && !self->ended && !self->must_stop &&
                 !(life && !any_target && fn_7101161088(life));
    f32 room = -1.0f;
    if (!ready)
        return false;
    if (self->ai && fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(self->ai), &room) && IsWithin(room, 30.0f))
        return false;

    bool hits = true;
    {
        CStrId collider(CStrId::Empty());
        UnkTakumakuAI_ovb0135* ai = self->ai;
        if (target && ai) {
            collider = *fn_71006d3ef0(ai);
            UnkKraidCreatureVec target_dir = fn_7100d7be08(target);
            UnkKraidCreatureVec dir = fn_7100d7be08(self->owner);
            f32 along = target_dir.x * dir.x + target_dir.y * dir.y + target_dir.z * dir.z;
            if (fn_71006d57f8(reinterpret_cast<UnkTakumakuAI_b66a4*>(self->ai)) && along > 0.001f)
                collider = *fn_71006d3efc(self->ai);
            else if (room > -0.001f && room < 120.0f && target_dir.y < 0.0f)
                collider = *fn_71006d3f08(self->ai);
        }
        if (self->ai && target_collision)
            hits = Hits(self, collision, collider, target_collision);
    }
    u64 action;
    if (!hits || !PickAction(self, self->ai, animation, room, turning, action))
        return false;
    if (!UnkSendAction(animation, action, 0xf4061ff25a2163d6, 0, AllLayers().bits))
        return false;
    self->struck = true;
    return true;
}
