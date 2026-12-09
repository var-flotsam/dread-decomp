// CObsydomithonAttack's unit (tools/tu_map.py unit 945): sends the owner's animation the attack's action,
// picked by whether the target lies behind the owner's facing and whether a charge pose plays; when a turn
// track takes it, asks the AI to turn toward the owner's side. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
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

const base::reflection::CClass* fn_7100c41d18();  // CCharClassObsydomithonChargePoseTrack::refl_GetClass

extern CStrId g_unk_71726f8e18 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726f8e20 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726f8e28 __attribute__((visibility("hidden")));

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

__attribute__((visibility("hidden"))) extern const UnkVec3_l62a3e8 g_unk_710164a320;
__attribute__((visibility("hidden"))) extern const UnkVec3_l62a3e8 g_unk_710164a32c;

// The id table's slot at +0x10c0, which the header does not name yet.
struct UnkIdTableView_l62a3e8 {
    u8 pad_0x0[0x10c0];
    CStrId field_0x10c0;
};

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
};

struct UnkTurnQuery_l62a3e8 {
    void** vtable;
    UnkVec3_l62a3e8 side;  // 0x8
    u8 flag;               // 0x14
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
        __builtin_memset(&side, 0, 13);
        field_0x1c = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

struct UnkObsydomithonAttack_l62a3e8 {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x44];
    s32 state;  // 0x54
};

void fn_710062a3e8(UnkObsydomithonAttack_l62a3e8* self, bool flag) {
    UnkMovement_l62a3e8* movement =
        self->owner ? static_cast<UnkMovement_l62a3e8*>(self->owner->field_0x1f0) : nullptr;
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    void* ai = self->owner ? self->owner->field_0x298 : nullptr;
    UnkAnimationComponent* animation =
        self->owner ? static_cast<UnkAnimationComponent*>(self->owner->field_0x220) : nullptr;
    if (!animation || !ai || !movement || !target)
        return;

    bool charging = fn_710117b348(animation, fn_7100c41d18());
    base::math::Vector3 facing = movement->vf_0x210();
    UnkActor* owner = self->owner;
    UnkVec3_l62a3e8 from = Pos(owner);
    UnkVec3_l62a3e8 to = Pos(target) - from;

    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    f32 dot = to.x * facing.x + to.y * facing.y + to.z * facing.z;
    const CStrId& id = dot < -0.001f ? g_unk_71726f8e20 : g_unk_71726f8e18;
    request.action = id.data->Key();
    if (!charging)
        request.action = g_unk_71726f8e28.data->Key();
    if (flag)
        request.insertFlags.bits |= 2;

    const UnkIdTableView_l62a3e8& table = reinterpret_cast<const UnkIdTableView_l62a3e8&>(GameManagerIdTable());
    UnkStruct_7101176ea8* component = reinterpret_cast<UnkStruct_7101176ea8*>(animation);
    if (!CAnimationComponent_SendActionRequestRecordToTrack(
            component, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), table.field_0x10c0.data->Key()))
        return;

    UnkAction_l62a3e8* action =
        static_cast<UnkAction_l62a3e8*>(fn_7101176d34(component, reinterpret_cast<void*>(request.action)));
    if (action && fn_710006ba58(action->tracks, fn_7100d2b3a8())) {
        UnkTurnQuery_l62a3e8 query;
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
        query.side = m.m[2] >= 0.0f ? g_unk_710164a320 : g_unk_710164a32c;
        query.flag = 1;
        fn_71006f4b0c(ai, &query, 0);
    }
    self->state = 6;
}
