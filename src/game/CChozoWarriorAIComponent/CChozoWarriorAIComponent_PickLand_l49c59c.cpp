// CChozoWarriorAIComponent's unit (733): works out how far the owner has to go sideways to reach its target without
// leaving its path, picks the one of three actions whose motion goes nearest that far, and notes how much that motion
// has to be stretched (+0x149ac). Returns the action's id, empty when there is no target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU2702.h"
#include "game/UnkTimeline.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkMotionTracks;

// The three actions.
extern CStrId g_unk_71726d12d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d12d8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d12e0 __attribute__((visibility("hidden")));

struct UnkWarriorTunable_l49c59c {
    u8 pad_0x0[0x800];
    f32 high_target_extra;  // 0x800: added to the distance of a target high above
};

struct UnkWarriorAIVtbl_l49c59c {
    u8 pad_0x0[0x3c8];
    f32 (*vf_0x3c8)(UnkWarriorAI_l49c59c* self);
    u8 pad_0x3d0[0x840 - 0x3d0];
    f32 (*vf_0x840)(UnkWarriorAI_l49c59c* self);
};

// The jump's record (0x149a8, as fn_710049c2f4 fills it) from its stretch on.
struct UnkWarriorJump_l49c59c {
    f32 stretch;  // 0x0
    u8 pad_0x4[0x20];
    UnkWarriorTunable_l49c59c* tunable;  // 0x24
} __attribute__((packed, aligned(4)));

struct UnkWarriorAI_l49c59c {
    UnkWarriorAIVtbl_l49c59c* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x149ac - 0x38];
    UnkWarriorJump_l49c59c jump;  // 0x149ac
};
static_assert(__builtin_offsetof(UnkWarriorAI_l49c59c, jump) == 0x149ac, "layout");

// The room the owner keeps from its path's ends.
static inline f32 ReachOffset(UnkWarriorAI_l49c59c* self, void* tracked) {
    UnkAIReach reach = fn_7100977b90(tracked);
    return self->vtable->vf_0x3c8(self) + reach.radius * -0.5f;
}

static inline f32 PathStart(UnkWarriorAI_l49c59c* self) {
    f32 base;
    CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self), &base);
    f32 offset = ReachOffset(self, self->owner->field_0x1f8);
    return base - offset;
}

static inline f32 PathEnd(UnkWarriorAI_l49c59c* self) {
    f32 base;
    fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self), &base);
    f32 offset = ReachOffset(self, self->owner->field_0x1f8);
    return base + offset;
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline f32 Clamp(f32 v, f32 low, f32 high) {
    return v <= low ? low : (v >= high ? high : v);
}

CStrId fn_710049c59c(UnkWarriorAI_l49c59c* self) {
    auto* ai = reinterpret_cast<ReflectedObject*>(self);
    CStrId action(g_empty_text, true);
    UnkActor* owner = self->owner;
    void* animation = owner->field_0x220;
    void* tracked = owner->field_0x1f8;
    UnkActor* target = fn_7100d7c990(owner);
    if (animation && tracked && target) {
        UnkWarriorJump_l49c59c& jump = self->jump;
        f32 limit;
        u32 parts;
        f32 edge;
        if (fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2] >= 0.0f) {
            fn_71010fc554(ai, &limit);
            edge = PathEnd(self);
        } else {
            fn_71010fc5fc(ai, &limit);
            edge = PathStart(self);
        }
        f32 room = fabsf(edge - self->owner->field_0x44) - self->vtable->vf_0x840(self);
        f32 distance = target->field_0x44 - self->owner->field_0x44;
        if (CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack(reinterpret_cast<UnkWarriorAI*>(self))) {
            f32 side = Sign(distance);
            distance += jump.tunable->high_target_extra * side;
        }
        distance = fabsf(distance);
        if (limit < distance)
            distance = limit;
        UnkAIReach reach = fn_7100977b90(tracked);
        f32 wanted = Clamp(distance, self->vtable->vf_0x3c8(self) + reach.radius * -0.5f, room);

        const CStrId* const actions[] = {&g_unk_71726d12d0, &g_unk_71726d12d8, &g_unk_71726d12e0};
        f32 length = 0.0f;
        f32 nearest = 3.4028235e38f;
        for (const CStrId* id : actions) {
            u64 key = id->data->Key();
            UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101176e0c(
                static_cast<UnkStruct_7101176ea8*>(animation), key,
                fn_7101177be0(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xf4061ff25a2163d6ull)
                    .value));
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            UnkMotionTracks* tracks = timeline->tracks;
            parts = UnkFlagsAll_71007142e8().bits;
            fn_7100b8b3bc(timeline, &motion, tracks, &parts, 0.0f, timeline->frame_count);
            f32 sideways = motion.xform.m[2][3];
            f32 difference = fabsf(sideways - wanted);
            if (difference < nearest) {
                action = *id;
                nearest = difference;
                length = sideways;
            }
        }
        jump.stretch = wanted / length;
    }
    return action;
}
