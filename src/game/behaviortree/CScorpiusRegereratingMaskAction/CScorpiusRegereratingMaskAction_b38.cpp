// behaviortree::CScorpiusRegereratingMaskAction: ending the action. After the base step, hands the
// owner's target (+0x298) a kind-5 block facing along the third column of the owner's matrix, stops
// listening (the link at +0x38) through the weak handle at +0x50 and resets the tunable value at
// +0xac of g_tunable_char_class_tweak_play_rate_track to 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkBlock_7101a25b10.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMaskTunable {
    u8 pad_0x0[0xac];
    f32 field_0xac;
};

struct UnkGlobal2;

struct UnkMaskAction {
    u8 pad_0x0[0x18];
    UnkActor* owner;
    u8 pad_0x20[0x18];
    u8 link[0x18];  // 0x38
    WeakHandle* handle;  // 0x50
};

void fn_710068cf4c(UnkMaskAction* self) {
    fn_7100394bd4(self);
    UnkActor* owner = self->owner;
    if (owner) {
        if (void* target = owner->field_0x298) {
            UnkBlock_7101a25b10 params;
            params.field_0x8.value = {};
            params.field_0x8.has_value = false;
            params.field_0x30 = 0;
            params.field_0x20 = nullptr;
            params.field_0x28 = nullptr;
            params.vtable = g_unk_7101a25b10 + 2;
            params.field_0x39 = 0;
            params.field_0x3b = 0;
            params.field_0x3d = 0;
            params.field_0x34 = 5;
            params.field_0x18 = 0;
            params.field_0x1c = 1;
            const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
            f32 x = m.m[2];
            f32 y = m.m[6];
            f32 z = m.m[10];
            params.field_0x8.value = {x, y, z};
            params.field_0x8.has_value = true;
            fn_71006f4b0c(target, &params, 0);
        }
    }
    if (WeakHandle* handle = self->handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->link);
        ResetRef(&self->handle);
    }
    reinterpret_cast<UnkMaskTunable*>(&g_tunable_char_class_tweak_play_rate_track)->field_0xac = 1.0f;
}
