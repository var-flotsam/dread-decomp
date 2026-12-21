// CChozoWarriorAIComponent unit: a goal position along x from the path end (facing < 0: the first leg's start
// less the offset, else the other end plus it), the sideways size of one animation's motion, and an aim record
// of the position, an angle and a height; the owner's target is told which way it faces. Returns a string id.
// Names and layouts are placeholders.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU2702.h"
#include "game/UnkTimeline.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726d1278;

struct UnkKeyHolder_l49c2f4 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};
extern UnkKeyHolder_l49c2f4 g_unk_71726d12d0;

struct UnkMotionTracks;

struct UnkFacingQuery_l49c2f4 {
    void** vtable;
    f32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkFacingQuery_l49c2f4() {
        vtable = g_unk_7101a24b58 + 2;
        __builtin_memset(&field_0x8, 0, 13);
        field_0x1c = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

struct UnkWarriorTarget_l49c2f4;

struct UnkWarriorOwner_l49c2f4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x38 - sizeof(base::math::Matrix44)];
    void* tracked;  // 0x1f8
    u8 pad_0x200[0x220 - 0x200];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    UnkWarriorTarget_l49c2f4* target;  // 0x298
};

struct UnkWarriorAI_l49c2f4;

struct UnkWarriorAIVtbl_l49c2f4 {
    u8 pad_0x0[0x3c8];
    f32 (*vf_0x3c8)(UnkWarriorAI_l49c2f4* self);
};

struct UnkAimRecord_l49c2f4 {
    f32 angle;
    f32 field_0x4;
    f32 x;
    f32 height;
    f32 field_0x10;
};

struct UnkWarriorAI_l49c2f4 {
    UnkWarriorAIVtbl_l49c2f4* vtable;
    u8 pad_0x8[0x28];
    UnkWarriorOwner_l49c2f4* owner;  // 0x30
    u8 pad_0x38[0x14970];
    UnkAimRecord_l49c2f4 aim;  // 0x149a8
};
static_assert(__builtin_offsetof(UnkWarriorAI_l49c2f4, aim) == 0x149a8, "layout");

CStrId fn_710049c2f4(base::reflection::ReflectedObject* ai_in, f32 facing) {
    UnkWarriorAI_l49c2f4* self = reinterpret_cast<UnkWarriorAI_l49c2f4*>(ai_in);
    UnkChozoWarriorAI_b66a2* ai = reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self);
    f32 x;
    {
        f32 base;
        if (facing < 0.0f) {
            CAIComponent_GetPathFirstLegStartX(ai, &base);
            UnkAIReach reach = fn_7100977b90(self->owner->tracked);
            f32 offset = self->vtable->vf_0x3c8(self) + reach.radius * -0.5f;
            x = base - offset;
        } else {
            fn_71010fc284(ai, &base);
            UnkAIReach reach = fn_7100977b90(self->owner->tracked);
            f32 offset = self->vtable->vf_0x3c8(self) + reach.radius * -0.5f;
            x = base + offset;
        }
    }
    UnkStruct_7101176ea8* animation = self->owner->animation;
    UnkAnimationComponent* component = reinterpret_cast<UnkAnimationComponent*>(animation);
    UnkTimeline* timeline = static_cast<UnkTimeline*>(
        fn_7101176e0c(animation, g_unk_71726d12d0.key, fn_7101177be0(component, 0xf4061ff25a2163d6ull).value));
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    {
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    }
    f32 height = fabsf(motion.xform.m[1][3]);
    self->aim.angle = atan2f(height, fabsf(self->owner->xform.m[3] - x));
    f32 base_height = self->owner->xform.m[7];
    self->aim.field_0x10 = 0.0f;
    self->aim.field_0x4 = 0.0f;
    self->aim.x = x;
    self->aim.height = height + base_height;
    if (UnkWarriorTarget_l49c2f4* target = self->owner->target) {
        UnkFacingQuery_l49c2f4 query;
        f32 side = fn_710002614c(&self->owner->xform).m[2];
        query.field_0x14 = 1;
        query.field_0x8 = (side > 0.0f) - (side < 0.0f);
        fn_71006f4b0c(target, &query, 0);
    }
    return g_unk_71726d1278;
}
