// CShakernautPiercingLaserAttack's unit: picks the id of the next action, by the AI component's facing
// while g_unk_7172705ce8 plays, else from the playing init attack track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CShakernautPiercingLaserAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CCharClassShakernautInitAttackTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkShakernautFacing_l6a6eac {
    f32 x;
    f32 y;
};

struct UnkShakernautAI_l6a6eac : ReflectedObject {
    u8 pad_0x8[0x14810 - 0x8];
    UnkShakernautFacing_l6a6eac facing;  // 0x14810
};

struct UnkShakernautAttack_l6a6eac {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

bool fn_71006af438(UnkShakernautAI_l6a6eac* self, const Vector3* target, bool* out);

// The AI component as a CShakernautAIComponent, or null when it is none.
static inline UnkShakernautAI_l6a6eac* ShakernautAI(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71006ad0a4())
               ? static_cast<UnkShakernautAI_l6a6eac*>(object)
               : nullptr;
}

// The motion over the whole timeline, every channel.
static inline void Sample(UnkTimeline* timeline, UnkStruct_71007142e8* motion) {
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

const CStrId* fn_71006a6eac(UnkShakernautAttack_l6a6eac* self) {
    CStrId id(*fn_7101177ae8(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                             0xf4061ff25a2163d6));
    UnkShakernautAI_l6a6eac* ai = ShakernautAI(static_cast<ReflectedObject*>(self->owner->field_0x240));
    const UnkShakernautFacing_l6a6eac& facing = ai->facing;
    if (id == g_unk_7172705ce8)
        return facing.x + facing.y * 0.0f > 0.0f ? &g_unk_7172705c70[0] : &g_unk_7172705c70[1];

    UnkTrackQuery query = {CCharClassShakernautInitAttackTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), &query);
    if (query.result) {
        CStrId name(static_cast<CCharClassShakernautInitAttackTrack*>(query.result)->sAction);
        UnkStruct_7101176ea8* animations = static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220);
        if (animations) {
            UnkTimeline* timeline = static_cast<UnkTimeline*>(
                fn_7101176d34(animations, reinterpret_cast<void*>(name.data->Key())));
            if (timeline) {
                UnkStruct_71007142e8 motion;
                fn_71007142e8(&motion);
                Sample(timeline, &motion);
                const f32 reach = motion.xform.m[2][3];
                UnkActor* owner = self->owner;
                const Vector3 position = Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
                const Vector3 offset(reach * facing.x, reach * facing.y, 0.0f);
                const Vector3 target = position + offset;
                bool out = false;
                bool reached = fn_71006af438(ai, &target, &out);
                CCharClassShakernautInitAttackTrack* track =
                    static_cast<CCharClassShakernautInitAttackTrack*>(query.result);
                return reached ? &track->sAction : &track->sInPosAction;
            }
        }
    }
    return &g_empty_str_id;
}
