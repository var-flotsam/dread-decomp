// Unit 437 (CAimComponent): while the aim angle is between a quarter turn and its limit and the facing
// differs from the aim's side, plays the animation the owner's CCharClassTweakInvertAnalogAimActionTrack
// asks for, or else the one the current action's timeline event asks for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTimeline.h"
#include "game/UnkXformNode.h"
#include "game/nn/time.h"
#include "types.h"

const base::global::CStrId* fn_7101177cac(UnkAnimationComponent* self, u64 key);

// A track or timeline event that fills a request in.
struct UnkInvertSource_l35343c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

struct UnkInvertAim_l35343c {
    u8 pad_0x0[0x58];
    f32 side;  // 0x58
};

struct UnkInvertOwner_l35343c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x15c];
    UnkInvertAim_l35343c* aim;  // 0x1f0
    u8 pad_0x1f8[0x10];
    void* field_0x208;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkInvertOwner_l35343c, aim) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkInvertOwner_l35343c, animation) == 0x220, "layout");

// The aim's angle from straight ahead.
struct UnkInvertAngle_l35343c {
    f32 value;

    // Whether it has turned past straight up.
    bool IsPastVertical() const { return value > 1.5707964f; }
};

struct UnkInvertSelf_l35343c {
    u8 pad_0x0[0x30];
    UnkInvertOwner_l35343c* owner;  // 0x30
    u8 pad_0x38[0x280];
    UnkInvertAngle_l35343c angle;  // 0x2b8
};
static_assert(__builtin_offsetof(UnkInvertSelf_l35343c, angle) == 0x2b8, "layout");

static const u64 kActionTrack = 0xf4061ff25a2163d6;

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

static inline ActionInsertRequest DefaultRequest() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

static inline bool SendRequest(UnkAnimationComponent* animation, const ActionInsertRequest& request) {
    return CAnimationComponent_SendActionRequestRecordToTrack(
        reinterpret_cast<UnkStruct_7101176ea8*>(animation),
        reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kActionTrack);
}

bool fn_710035343c(void* component) {
    auto* self = static_cast<UnkInvertSelf_l35343c*>(component);
    f32 limit = self->owner->field_0x208 ? 4.712389f : 4.1887903f;
    UnkInvertAim_l35343c* aim = self->owner->aim;
    if (!(self->angle.value < limit) || !aim || !self->angle.IsPastVertical())
        return false;
    bool faces_away = aim->side != Sign(self->owner->xform.GetAngle().y);
    if (!faces_away)
        return false;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;

    UnkTrackQuery query = {fn_7100c5c0fc(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    ActionInsertRequest request = DefaultRequest();
    if (query.result)
        reinterpret_cast<UnkInvertSource_l35343c*>(query.result)->vf_0x18(&request);
    if (request.action == -1) {
        u64 action = fn_7101177cac(animation, kActionTrack)->data->Key();
        auto* timeline = static_cast<UnkTimeline*>(fn_7101176d34(
            reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(action)));
        if (!timeline)
            return false;
        const base::reflection::CClass* cls = fn_7100c5c0fc();
        s32 frame_count = timeline->frame_count;
        UnkTimelineEvent* event = fn_710006bb80(frame_count - 1, &timeline->events, cls, frame_count);
        if (!event)
            return false;
        request = DefaultRequest();
        reinterpret_cast<UnkInvertSource_l35343c*>(event)->vf_0x18(&request);
    }
    return request.action != -1 && SendRequest(animation, request);
}
