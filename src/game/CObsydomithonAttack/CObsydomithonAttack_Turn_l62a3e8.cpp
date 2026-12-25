// CObsydomithonAttack's unit (tools/tu_map.py unit 945): sends the owner's animation the attack's action,
// picked by whether the target lies behind the owner's facing and whether a charge pose plays; when a turn
// track takes it, asks the AI to turn toward the owner's side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/nn/time.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

extern CStrId g_unk_71726f8e18 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726f8e28 __attribute__((visibility("hidden")));

extern const CVector3D g_unk_710164a320 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164a32c __attribute__((visibility("hidden")));

struct UnkVec3_l62a3e8 {
    f32 x, y, z;
};
static inline UnkVec3_l62a3e8 operator-(const UnkVec3_l62a3e8& a, const UnkVec3_l62a3e8& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

// An actor's position: the translation of its transform.
static inline UnkVec3_l62a3e8 Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

struct UnkMovement_l62a3e8 {
    void** vtable;

    // The way the owner faces.
    base::math::Vector3 vf_0x210() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkMovement_l62a3e8*)>(vtable[0x210 / 8])(this);
    }
};

struct UnkAction_l62a3e8 {
    u8 pad_0x0[0x170];
    u8 tracks[8];  // 0x170

    // Whether one of the action's tracks is of the class.
    bool Plays(const base::reflection::CClass* track) { return fn_710006ba58(tracks, track); }
};

// The block sent to the owner's +0x298 to turn it (vtable g_unk_7101a24b58).
struct UnkTurnQuery_l62a3e8 {
    void** vtable;
    CVector3D side;  // 0x8
    u8 has_side;     // 0x14
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkTurnQuery_l62a3e8() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
        has_side = 0;
    }
    // Turns the actor the way `dir` points.
    void Set(const CVector3D& dir) {
        side = dir;
        has_side = 1;
    }
};

struct UnkObsydomithonAttack_l62a3e8 {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x44];
    s32 state;  // 0x54

    // The owner's parts, null without an owner.
    UnkMovement_l62a3e8* Movement() const {
        return owner ? static_cast<UnkMovement_l62a3e8*>(owner->field_0x1f0) : nullptr;
    }
    UnkActor* Target() const { return owner ? fn_7100d7c990(owner) : nullptr; }
    void* AI() const { return owner ? owner->field_0x298 : nullptr; }
    UnkAnimationComponent* Animation() const {
        return owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    }
};

void fn_710062a3e8(UnkObsydomithonAttack_l62a3e8* self, bool flag) {
    UnkMovement_l62a3e8* movement = self->Movement();
    UnkActor* target = self->Target();
    void* ai = self->AI();
    UnkAnimationComponent* animation = self->Animation();
    bool can_turn = movement && target && ai;
    if (!(animation && can_turn))
        return;

    bool charging = fn_710117b348(animation, fn_7100c41d18());
    base::math::Vector3 facing = movement->vf_0x210();
    UnkVec3_l62a3e8 to = Pos(target) - Pos(self->owner);

    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    f32 dot = to.x * facing.x + to.y * facing.y + to.z * facing.z;
    // Two ids in a row: the target ahead of the owner, then behind it.
    const CStrId* ids = &g_unk_71726f8e18;
    request.action = (dot < -0.001f ? ids + 1 : ids)->data->Key();
    if (!charging)
        request.action = g_unk_71726f8e28.data->Key();
    if (flag)
        request.insertFlags.bits |= 2;

    UnkStruct_7101176ea8* component = reinterpret_cast<UnkStruct_7101176ea8*>(animation);
    if (!CAnimationComponent_SendActionRequestRecordToTrack(
            component, reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
            GameManagerIdTable().field_0x10c0.data->Key()))
        return;

    UnkAction_l62a3e8* action =
        static_cast<UnkAction_l62a3e8*>(fn_7101176d34(component, reinterpret_cast<void*>(request.action)));
    if (action && action->Plays(fn_7100d2b3a8())) {
        UnkTurnQuery_l62a3e8 query;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        query.Set(m.m[2] >= 0.0f ? g_unk_710164a320 : g_unk_710164a32c);
        fn_71006f4b0c(ai, &query, 0);
    }
    self->state = 6;
}
