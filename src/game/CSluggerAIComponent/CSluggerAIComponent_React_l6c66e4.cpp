// CSluggerAIComponent unit (tools/tu_map.py): after the AI component's fn_7101105c94, when `actor` is the
// owner's (+0x30) actor (fn_7100d7c990), the owner's animation component (+0x220) plays none of six track
// classes and the owner is not frozen (+0x2c8, fn_71007f9f20), sends the animation component one of four
// hashes by side (whether `actor` is behind the owner) and by whether the enemy movement's current id
// plays (fn_710117ae38); when the actor is behind and the send took, hands the owner's +0x298 a facing
// query (fn_71006f4b0c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkWarLotusAI;

// The two facings the query turns the owner to.
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a768;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a774;

// The block sent to the owner's +0x298 to turn it (vtable g_unk_7101a24b58).
struct UnkSluggerTurnQuery_l6c66e4 {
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

    UnkSluggerTurnQuery_l6c66e4() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8.x = 0.0f;
        field_0x8.y = 0.0f;
        field_0x8.z = 0.0f;
        field_0x14 = 0;
    }
    // Turns the actor the way `dir` points.
    void Set(const CVector3D& dir) {
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

struct UnkSluggerAction_l6c66e4 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkSluggerMovement_l6c66e4 : ReflectedObject {
    u8 pad_0x8[0x88];
    UnkSluggerAction_l6c66e4* action;  // 0x90
};

struct UnkSluggerMovementSlot_l6c66e4 {
    u8 pad_0x0[0x10];
    UnkSluggerMovement_l6c66e4* movement;
};

struct UnkSluggerOwner_l6c66e4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38; m[3], m[7], m[11] are the position
    u8 pad_0x78[0x1a0];
    UnkSluggerMovementSlot_l6c66e4* movement_slot;  // 0x218
    UnkAnimationComponent* animation;               // 0x220
    u8 pad_0x228[0x70];
    void* facing;  // 0x298
    u8 pad_0x2a0[0x28];
    void* frozen;  // 0x2c8
};
static_assert(__builtin_offsetof(UnkSluggerOwner_l6c66e4, frozen) == 0x2c8, "layout");

struct UnkSluggerAI_l6c66e4 {
    u8 pad_0x0[0x30];
    UnkSluggerOwner_l6c66e4* owner;
};

static inline UnkSluggerMovement_l6c66e4* MovementOf(UnkSluggerOwner_l6c66e4* owner) {
    if (!owner->movement_slot)
        return nullptr;
    UnkSluggerMovement_l6c66e4* movement = owner->movement_slot->movement;
    if (!movement)
        return nullptr;
    return fn_710009d50c(movement->refl_GetDynamicClass(), fn_710095629c()) ? movement : nullptr;
}

struct UnkSluggerPos_l6c66e4 {
    f32 x, y, z;
};

static inline UnkSluggerPos_l6c66e4 operator-(const UnkSluggerPos_l6c66e4& a, const UnkSluggerPos_l6c66e4& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline UnkSluggerPos_l6c66e4 Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline UnkSluggerPos_l6c66e4 Pos(const UnkSluggerOwner_l6c66e4* owner) {
    return {owner->transform.m[3], owner->transform.m[7], owner->transform.m[11]};
}

// Whether the owner can play a reaction.
static inline bool CanReact(bool animated, bool active) {
    return animated && active;
}

void fn_71006c66e4(UnkSluggerAI_l6c66e4* self, UnkActor* actor) {
    fn_7101105c94(reinterpret_cast<UnkWarLotusAI*>(self));
    UnkSluggerOwner_l6c66e4* owner = self->owner;
    UnkAnimationComponent* animation = owner ? owner->animation : nullptr;
    UnkSluggerMovement_l6c66e4* movement = owner ? MovementOf(owner) : nullptr;
    void* frozen = self->owner ? self->owner->frozen : nullptr;
    if (!actor)
        return;
    if (fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)) != actor)
        return;
    if (animation) {
        if (fn_710117b348(animation, fn_7100d1b068()))
            return;
        if (fn_710117b348(animation, fn_7100cee4b8()))
            return;
        if (fn_710117b348(animation, fn_7100d2b3a8()))
            return;
        if (fn_710117b348(animation, fn_7100ceda9c()))
            return;
        if (fn_710117b348(animation, fn_7100d253f8()))
            return;
        if (fn_710117b348(animation, fn_7100cf3508()))
            return;
    }
    bool active = !frozen || !fn_71007f9f20(frozen);
    if (!CanReact(animation != nullptr, active))
        return;

    bool playing = movement ? fn_710117ae38(animation, movement->action->id, false) : false;
    UnkSluggerPos_l6c66e4 d = Pos(actor) - Pos(self->owner);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    const UnkSluggerPos_l6c66e4 forward = {m.m[2], m.m[6], m.m[10]};
    f32 ahead = d.x * forward.x + d.y * forward.y + d.z * forward.z;
    bool behind = ahead < -0.001f;
    const u64 moving_id = behind ? 0x8704b8cc4ce83b2cull : 0x6559ff66e3642724ull;
    const u64 resting_id = behind ? 0xa5e3339d6e2192ceull : 0xc712109584240aa7ull;
    const u64 id = playing ? moving_id : resting_id;
    bool sent = UnkSendAction(animation, id, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
    if (behind && sent) {
        UnkSluggerOwner_l6c66e4* body = self->owner;
        if (void* facing = body->facing) {
            UnkSluggerTurnQuery_l6c66e4 query;
            const base::math::Matrix44& n = fn_710002614c(&body->transform);
            query.Set(n.m[2] >= 0.0f ? g_unk_710164a768 : g_unk_710164a774);
            fn_71006f4b0c(facing, &query, 0);
        }
    }
}
