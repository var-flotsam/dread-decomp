// CEmmyAIComponent's unit (tools/tu_map.py unit 811): paces a smart link's motion against the distance left, or
// sends the next action of the invalid zone track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkActionSend.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU811.h"
#include "game/UnkTimeline.h"
#include "game/UnkTimelineRun.h"
#include "reflected/CCharClassEmmySmartLinkInvalidZoneTrack.h"
#include "types.h"

u64 fn_71010c956c(char* p0);

// The object fn_71010c956c returns: slot +0x60 fills in the request for an action.
struct UnkActionSource_l55b6ec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(const u32* id, ActionInsertRequest* request, bool flag);
};

struct UnkAiState_l55b6ec {
    u8 pad_0x0[0x6f8];
    u32 field_0x6f8;
};

struct UnkEmmyOwner_l55b6ec {
    u8 pad_0x0[0x218];
    UnkAiState_l55b6ec* field_0x218;
    UnkAnimationComponent* animations;  // 0x220
};

struct UnkEmmyAI_l55b6ec {
    u8 pad_0x0[0x30];
    UnkEmmyOwner_l55b6ec* owner;  // 0x30
    u8 pad_0x38[0x2a6b0 - 0x38];
    f32 speed_ratio;  // 0x2a6b0
};

struct UnkMotionParts_l55b6ec {
    u32 bits;
};

static inline void Sample(UnkTimeline* timeline, UnkStruct_71007142e8* motion, f32 from, f32 to) {
    UnkMotionTracks* tracks = timeline->tracks;
    UnkMotionParts_l55b6ec parts;
    parts.bits = UnkFlagsAll_71007142e8().bits;
    fn_7100b8b3bc(timeline, motion, tracks, &parts.bits, from, to);
}

// Slows or speeds the motion by the ratio.
static inline void ScaleMotion(UnkEmmyAI_l55b6ec* self, UnkStruct_71007142e8* motion) {
    motion->vector.x = self->speed_ratio * motion->vector.x;
    motion->field_0x6c = self->speed_ratio * motion->field_0x6c;
}

static const u64 kActionTrack = 0xf4061ff25a2163d6;

void fn_710055b6ec(UnkEmmyAI_l55b6ec* self, UnkStruct_71007142e8* motion) {
    self->speed_ratio = 1.0f;
    UnkTimeline* track = static_cast<UnkTimeline*>(fn_7101177d2c(self->owner->animations, kActionTrack));
    if (!track)
        return;
    const base::reflection::CClass* zone_class = CCharClassEmmySmartLinkInvalidZoneTrack::refl_GetClass();
    UnkTimelineRun_ovb0044 run = fn_710006b990(reinterpret_cast<UnkTimelineEntries_ovb0044*>(&track->events),
                                               reinterpret_cast<u64>(zone_class));
    if (run.count != 2)
        return;
    CCharClassEmmySmartLinkInvalidZoneTrack** zones = reinterpret_cast<CCharClassEmmySmartLinkInvalidZoneTrack**>(run.first);
    CCharClassEmmySmartLinkInvalidZoneTrack* first = zones[0];
    CCharClassEmmySmartLinkInvalidZoneTrack* second = zones[1];
    const f32 first_start = first->start;
    const f32 first_end = first->end;
    const f32 second_end = second->end;
    f32 distance = -1.0f;
    fn_7100546738(reinterpret_cast<UnkEmmyLabAI_A2_b70*>(self), &distance, false);
    const f32 time = fn_7101177ea0(self->owner->animations, kActionTrack);
    if (distance > 0.0f) {
        const f32 frames = track->frame_count;
        UnkStruct_71007142e8 before;
        fn_71007142e8(&before);
        if (time < first_start)
            Sample(track, &before, time, first_start);
        UnkStruct_71007142e8 inside;
        fn_71007142e8(&inside);
        if (time < first_end)
            Sample(track, &inside, time > first_start ? time : first_start, first_end);
        UnkStruct_71007142e8 between;
        fn_71007142e8(&between);
        if (time < second_end)
            Sample(track, &between, time > first_end ? time : first_end, second_end);
        UnkStruct_71007142e8 after;
        fn_71007142e8(&after);
        Sample(track, &after, time > second_end ? time : second_end, frames);

        const f32 before_length = __builtin_fabsf(before.xform.m[2][3]);
        const f32 inside_length = __builtin_fabsf(inside.xform.m[2][3]);
        const f32 between_length = __builtin_fabsf(between.xform.m[2][3]);
        const f32 after_length = __builtin_fabsf(after.xform.m[2][3]);
        const f32 to_inside = before_length + inside_length;
        const f32 to_between = to_inside + between_length;
        const f32 total = to_between + after_length;

        if (total >= distance) {
            if (distance <= before_length || distance > to_between) {
                if (!(distance > to_between) || distance <= before_length)
                    return;
                self->speed_ratio = distance / total;
                ScaleMotion(self, motion);
            } else {
                if ((before_length > 20.0f || first->sAction.data != &g_string_pool->empty) &&
                    distance <= to_inside) {
                    if (first->sAction.data == &g_string_pool->empty)
                        self->speed_ratio = distance / before_length;
                    else
                        UnkSendAction(self->owner->animations, first->sAction.data->Key(), kActionTrack, 0,
                                      g_action_blend_time_default, g_anim_time_ref_from_playing_fraction,
                                      base::global::timeline::AllLayers().bits);
                } else if (second->sAction.data == &g_string_pool->empty) {
                    self->speed_ratio = distance / total;
                } else {
                    UnkSendAction(self->owner->animations, second->sAction.data->Key(), kActionTrack, 0,
                                  g_action_blend_time_default, g_anim_time_ref_from_playing_fraction,
                                  base::global::timeline::AllLayers().bits);
                }
                ScaleMotion(self, motion);
            }
        } else {
            UnkActionSource_l55b6ec* source = reinterpret_cast<UnkActionSource_l55b6ec*>(
                fn_71010c956c(reinterpret_cast<char*>(self->owner->field_0x218)));
            UnkAnimationComponent* animations = self->owner->animations;
            if (!animations || !source)
                return;
            u32 id = self->owner->field_0x218->field_0x6f8;
            ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                        base::global::timeline::AllLayers().bits);
            source->vf_0x60(&id, &request, true);
            if (request.action == -1)
                return;
            UnkTimeline* next = static_cast<UnkTimeline*>(
                fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animations),
                              reinterpret_cast<void*>(request.action)));
            if (!next)
                return;
            UnkStruct_71007142e8 rest;
            fn_71007142e8(&rest);
            const f32 rest_frames = next->frame_count;
            UnkMotionTracks* tracks = next->tracks;
            UnkMotionParts_l55b6ec parts;
            parts.bits = UnkFlagsAll_71007142e8().bits;
            fn_7100b8b3bc(next, &rest, tracks, &parts.bits, time, rest_frames);
            const f32 rest_length = __builtin_fabsf(rest.xform.m[2][3]);
            if (distance > rest_length) {
                UnkSendAction(self->owner->animations, request.action, kActionTrack, 0,
                              g_action_blend_time_default, g_anim_time_ref_from_playing_fraction,
                              base::global::timeline::AllLayers().bits);
            }
        }
    } else {
        UnkActionSource_l55b6ec* source = reinterpret_cast<UnkActionSource_l55b6ec*>(
            fn_71010c956c(reinterpret_cast<char*>(self->owner->field_0x218)));
        UnkAnimationComponent* animations = self->owner->animations;
        if (!animations || !source)
            return;
        u32 id = self->owner->field_0x218->field_0x6f8;
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        source->vf_0x60(&id, &request, true);
        if (request.action == -1)
            return;
        if (!fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animations),
                           reinterpret_cast<void*>(request.action)))
            return;
        fn_7101176a88(reinterpret_cast<UnkActorTarget*>(self->owner->animations), true);
        UnkSendAction(self->owner->animations, request.action, kActionTrack, 0,
                      base::global::timeline::AllLayers().bits);
    }
}
