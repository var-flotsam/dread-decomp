// CSluggerSpitAttack unit: picks the animation to play from where the target is relative to the owner, sends it
// to the owner's track and, when that entry is a turn track, turns the owner toward the facing side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game/UnkTimeline.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/nn/time.h"
#include "game_s2/UnkParams.h"
#include "game/UnkActionSend.h"
#include "types.h"

#include <math.h>

using base::math::CVector3D;

extern const CVector3D g_unk_710164a740 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164a74c __attribute__((visibility("hidden")));

struct UnkSluggerSpitAttack_l6c2290;
base::math::Vector3 fn_71006c12e8(UnkSluggerSpitAttack_l6c2290* self, const base::math::Vector3& angles);

struct UnkSluggerBody_l6c2290 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    void* track;  // 0x220
    u8 pad_0x228[0x18];
    void* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* facing;  // 0x298
};

struct UnkSluggerSpitAttack_l6c2290 {
    void** vtable;
    UnkActor* owner;  // 0x8
};

struct UnkSluggerHelper_l6c2290 {
    void** vtable;

    void Probe(UnkActor* owner, f32* a, f32* b) {
        reinterpret_cast<void (*)(UnkSluggerHelper_l6c2290*, UnkActor*, f32*, f32*)>(vtable[0x90 / 8])(this, owner, a, b);
    }
};

struct UnkSluggerAI_l6c2290 {
    u8 pad_0x0[0x121e];
    u8 field_0x121e;
    u8 pad_0x121f[0x1610 - 0x121f];
    UnkSluggerHelper_l6c2290* helper;
};

// The block sent to the owner's +0x298 to turn it (vtable g_unk_7101a24b58).
struct UnkSluggerTurnQuery_l6c2290 {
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

    UnkSluggerTurnQuery_l6c2290() {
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

inline UnkSluggerBody_l6c2290* Body(UnkSluggerSpitAttack_l6c2290* self) {
    return reinterpret_cast<UnkSluggerBody_l6c2290*>(self->owner);
}

bool fn_71006c2290(UnkSluggerSpitAttack_l6c2290* self) {
    if (!self->owner)
        return false;
    void* track = Body(self)->track;
    UnkSluggerAI_l6c2290* ai = static_cast<UnkSluggerAI_l6c2290*>(Body(self)->ai);
    UnkSluggerHelper_l6c2290* helper = ai ? ai->helper : nullptr;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!track || !helper || !target)
        return false;

    u64 id = 0x3c17aba7ec884475;
    if (ai->field_0x121e) {
        base::math::Vector3 pos = fn_71006c12e8(self, Body(self)->xform.GetAngle());
        base::math::Vector3 to(target->field_0x44, target->field_0x54, target->field_0x64);
        f32 dx = to.x - pos.x;
        f32 dy = to.y - pos.y;
        f32 dz = to.z - pos.z;
        const base::math::Matrix44& m = Body(self)->xform.GetMatrix();
        base::math::Vector3 forward(m.m[2], m.m[6], m.m[10]);
        f32 dot = dx * forward.x + dy * forward.y + dz * forward.z;
        if (dot < -0.001f) {
            id = 0xa33389df26943559;
        } else {
            f32 b = -1.0f;
            f32 a = -1.0f;
            helper->Probe(self->owner, &b, &a);
            if (fabsf(dx) < a)
                id = 0x4f69fde1d1864450;
        }
    }

    void* entry = fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(track), reinterpret_cast<void*>(id));
    if (!UnkSendAction(track, id, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits))
        return false;

    const base::reflection::CClass* turn = fn_7100d2b3a8();
    if (fn_710006ba58(&static_cast<UnkTimeline*>(entry)->events, turn)) {
        UnkSluggerBody_l6c2290* body = Body(self);
        void* facing = body->facing;
        if (facing) {
            UnkSluggerTurnQuery_l6c2290 query;
            const base::math::Matrix44& m = body->xform.GetMatrix();
            query.Set(m.m[2] >= 0.0f ? g_unk_710164a74c : g_unk_710164a740);
            fn_71006f4b0c(facing, &query, 0);
        }
        fn_7101105e14(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(ai), 0.0f);
    }
    return true;
}
