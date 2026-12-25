// CAreaFXComponent's unit: when enabled and its animation is not already on a track, plays the named
// animation from a start frame while a scoped 0x100-byte object exists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

using base::global::CStrId;

struct UnkSelf_af41;
struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

struct UnkAreaFXOwner_l802244 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkAreaFXClass_l802244 {
    u8 pad_0x0[0x90];
    CStrId track;  // 0x90
};

struct UnkPayload_l802244 {
    u8 data[0x100];

    UnkPayload_l802244() { fn_71002b57bc(Object()); }
    ~UnkPayload_l802244() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkAreaFX_l802244 {
    u8 pad_0x0[0x30];
    UnkAreaFXOwner_l802244* owner;  // 0x30
    u8 pad_0x38[0x3f8 - 0x38];
    UnkAreaFXClass_l802244* char_class;  // 0x3f8
    bool enabled;                        // 0x400
    CStrId animation_name;               // 0x408
    f32 start_frame;                     // 0x410
};
static_assert(__builtin_offsetof(UnkAreaFX_l802244, start_frame) == 0x410, "UnkAreaFX_l802244 layout");

inline bool IsNamed_l802244(const CStrId& name) {
    return name.data != &g_string_pool->empty;
}

// Whether there is an animation component, an action name and a start frame that isn't negative.
static inline bool CanPlay(const UnkStruct_7101176ea8* animation, bool named, const f32& start_frame) {
    return animation && named && start_frame > -0.001f;
}

void fn_7100802244(UnkSelf_af41* component) {
    UnkAreaFX_l802244* self = reinterpret_cast<UnkAreaFX_l802244*>(component);
    UnkStruct_7101176ea8* animation = self->owner ? self->owner->animation : nullptr;
    if (!self->enabled)
        return;
    if (animation && self->char_class &&
        CAnimationComponent_FindTrackByNameHash(animation, self->char_class->track.data->Key()))
        return;

    UnkPayload_l802244 payload;
    if (CanPlay(animation, IsNamed_l802244(self->animation_name), self->start_frame)) {
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        request.action = self->animation_name.data->Key();
        request.start = AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, self->start_frame};
        request.insertFlags.bits = 2;
        CAnimationComponent_SendActionRequestRecordToTrack(
            animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    }
}
