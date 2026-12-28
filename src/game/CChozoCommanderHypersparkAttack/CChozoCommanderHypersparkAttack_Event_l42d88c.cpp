// CChozoCommanderHypersparkAttack's unit: on an event of kind 1 with a fixed id, turns the owner toward the
// actor it acts against, plays one of two actions by whether it now faces that way, and drops the weak
// handle at +0x90 after unlinking +0x78 from its target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkHypersparkVec_l42d88c {
    f32 x, y, z;
};

// The turn query handed to the owner's +0x298.
struct UnkHypersparkQuery_l42d88c {
    void** vtable;
    UnkHypersparkVec_l42d88c dir;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const UnkHypersparkVec_l42d88c& d) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        dir = d;
        field_0x14 = 1;
    }
};

struct UnkHypersparkEventId_l42d88c {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkHypersparkEventInner_l42d88c {
    u8 pad_0x0[0x38];
    UnkHypersparkEventId_l42d88c* field_0x38;
};

struct UnkHypersparkEventData_l42d88c {
    u8 pad_0x0[0x10];
    UnkHypersparkEventInner_l42d88c* field_0x10;
};

struct UnkHypersparkEvent_l42d88c {
    u32 kind;
    u8 pad_0x4[4];
    UnkHypersparkEventData_l42d88c* field_0x8;
};

struct UnkHypersparkAttack_l42d88c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x68];
    u8 field_0x78[0x18];
    WeakHandle* field_0x90;
};

static inline void SendAction(void* anim, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                              base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 1;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(anim, hash, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

bool fn_710042d88c(UnkHypersparkAttack_l42d88c* self, UnkHypersparkEvent_l42d88c* event) {
    if (event->kind != 1 || event->field_0x8->field_0x10->field_0x38->hash != 0xa6ff23059a36aeca)
        return true;

    void* anim = self->owner->field_0x220;
    void* steering = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (anim && steering && target) {
        f32 side = target->field_0x44 >= self->owner->field_0x44 ? 1.0f : -1.0f;
        UnkHypersparkQuery_l42d88c query;
        UnkHypersparkVec_l42d88c dir;
        dir.x = side;
        dir.y = 0.0f;
        dir.z = 0.0f;
        query.Set(dir);
        fn_71006f4b0c(steering, &query, 0);

        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        UnkHypersparkVec_l42d88c forward;
        forward.x = m.m[2];
        forward.y = m.m[6];
        forward.z = m.m[10];
        bool facing = dir.x * forward.x + dir.y * forward.y + dir.z * forward.z > 0.9f;
        switch (static_cast<int>(facing)) {
        case 1:
            base::reflection::UnkReflTypeIdArg facingMode;
            base::reflection::UnkReflTypeIdArg facingMask;
            SendAction(anim, 0x852da98eeecb34d2, &facingMode, &facingMask);
            break;
        default:
            base::reflection::UnkReflTypeIdArg turnMode;
            base::reflection::UnkReflTypeIdArg turnMask;
            SendAction(anim, 0xae812d60b2f7c8d3, &turnMode, &turnMask);
            break;
        }
    }

    if (WeakHandle* handle = self->field_0x90) {
        if (handle->target)
            fn_710117b3f0(handle->target, self->field_0x78);
        ResetRef(&self->field_0x90);
    }
    return false;
}
