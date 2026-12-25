// CEmmyProtoAIComponent's unit (tools/tu_map.py unit 791): starts the prototype EMMI's grab when the player is in
// reach. The EMMI must be ready, on the side the player looks away from, and close enough for the reach of the
// player's state 3 to cover the gap between the two shapes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726dd1f8;

struct UnkSlideState_ovb0004;
f32 fn_7100996dcc(UnkSlideState_ovb0004* self, bool alt);

// The property as a blackboard definition (game/UnkGameBlackboard.h): its qualified id at +0x10.
struct UnkGrabNamedId_l4fb1d0 : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};

// A collision shape whose bounds are brought up to date on demand.
struct UnkGrabShape_l4fb1d0 {
    void** vtable;
    u8 pad_0x8[0x38];
    f32 min[2];  // 0x40
    f32 max[2];  // 0x48
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    void UpdateBounds() { reinterpret_cast<void (*)(UnkGrabShape_l4fb1d0*)>(vtable[0x98 / 8])(this); }

    f32 Width() {
        if (dirty)
            UpdateBounds();
        return max[0] - min[0];
    }
};

struct UnkGrabState_l4fb1d0 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x1e4];
    UnkGuiKeyList keys;  // 0x1f8
};

struct UnkGrabMovement_l4fb1d0 {
    void** vtable;
    u8 pad_0x8[0x2d10];
    base::UnkCountedArray<UnkGrabState_l4fb1d0*, 16> states;  // 0x2d18

    UnkGrabShape_l4fb1d0* Shape() {
        return reinterpret_cast<UnkGrabShape_l4fb1d0* (*)(UnkGrabMovement_l4fb1d0*)>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkGrabActor_l4fb1d0 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38
    u8 pad_0x68[0x1a0];
    UnkGrabMovement_l4fb1d0* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0

    Vector3 Position() const { return Vector3(transform[0][3], transform[1][3], transform[2][3]); }
    const Matrix44& Facing() const { return fn_710002614c(reinterpret_cast<const Matrix44*>(transform)); }

    UnkGrabActor_l4fb1d0* Target() {
        return reinterpret_cast<UnkGrabActor_l4fb1d0*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(this)));
    }
};
static_assert(__builtin_offsetof(UnkGrabActor_l4fb1d0, movement) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkGrabActor_l4fb1d0, collision) == 0x2a0, "layout");

struct UnkGrabFlags_l4fb1d0 {
    bool active;  // 0x29f26
    u8 pad_0x1[0x7e2];
    bool tutorial;  // 0x2a709
    u8 pad_0x7e4;
    bool slomo;  // 0x2a70b
};

struct UnkEmmyProtoAI_l4fb1d0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkGrabActor_l4fb1d0* owner;  // 0x30
    u8 pad_0x38[0x29418 - 0x38];
    u8 slide_timer[0x29f26 - 0x29418];  // 0x29418
    UnkGrabFlags_l4fb1d0 state;         // 0x29f26

    bool CanGrab() { return reinterpret_cast<bool (*)(UnkEmmyProtoAI_l4fb1d0*)>(vtable[0x818 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyProtoAI_l4fb1d0, state) == 0x29f26, "layout");

static inline CGameBBPropID& TutoLaunchedId() {
    UnkGrabNamedId_l4fb1d0& def = reinterpret_cast<UnkGrabNamedId_l4fb1d0&>(g_unk_71726dd158);
    if (def.qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&def.qid, &def, g_empty_str_id);
    return def.qid;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71004fb1d0(UnkEmmyProtoAI_l4fb1d0* self) {
    if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->owner->Target()->movement)))
        return false;

    UnkGrabState_l4fb1d0* grab = base::FindState(self->owner->Target()->movement->states, 3);
    if (!grab)
        return false;

    UnkGrabActor_l4fb1d0* target = self->owner->Target();
    u8 ready = fn_710002fb70(self->slide_timer) || self->state.active;
    if (target && ready) {
        Vector3 pos = self->owner->Position();
        Vector3 target_pos = target->Position();
        f32 facing = target->Facing().m[2];
        if ((facing > 0.0f && pos.x > target_pos.x) || (facing < 0.0f && pos.x < target_pos.x)) {
            auto* shape =
                reinterpret_cast<UnkGrabShape_l4fb1d0*>(fn_71008640a4(self->owner->collision, &g_unk_71726dd1f8));
            UnkGrabShape_l4fb1d0* target_shape = target->movement->Shape();
            if (shape && target_shape) {
                f32 reach = fn_7100996dcc(reinterpret_cast<UnkSlideState_ovb0004*>(grab), false) + 42.0f;
                f32 gap = __builtin_fabsf(pos.x - target_pos.x) - shape->Width() * 0.5f -
                          target_shape->Width() * 0.5f - 5.0f;
                if (reach >= gap) {
                    self->state.tutorial = true;
                    self->state.slomo = false;
                    fn_710117662c(self->owner->Target()->animation, 0x10, 1000, true, false, -1.0f);
                    if (self->CanGrab() && self->owner->Target()->movement) {
                        CStrId& grab_key = TutoLaunchedId().id;
                        fn_710002fd10(&grab->keys, &grab_key);
                        CStrId& slide_key = TutoLaunchedId().id;
                        fn_710002fd10(reinterpret_cast<UnkGuiKeyList*>(self->slide_timer), &slide_key);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
