// CAreaFXComponent's unit: when enabled and its animation is not already on a track, plays the named
// animation from a start frame while a scoped 0x100-byte object exists. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

using base::global::CStrId;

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

    UnkPayload_l802244() {
        fn_71002b57bc(Object());
        // Barrier: keeps the compiler from duplicating the construction for the null-animation path.
        asm volatile("" ::: "memory");
    }
    ~UnkPayload_l802244() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkAreaFX_l802244 {
    u8 pad_0x0[0x30];
    UnkAreaFXOwner_l802244* owner;  // 0x30
    u8 pad_0x38[0x3f8 - 0x38];
    UnkAreaFXClass_l802244* charClass;  // 0x3f8
    bool enabled;                       // 0x400
    CStrId animationName;               // 0x408
    f32 startFrame;                     // 0x410
};
static_assert(__builtin_offsetof(UnkAreaFX_l802244, startFrame) == 0x410, "UnkAreaFX_l802244 layout");

// CLEANUP(steering): barrier: keeps one construction of the scoped object shared by both paths
void fn_7100802244(UnkAreaFX_l802244* self) {
    UnkStruct_7101176ea8* animation = self->owner ? self->owner->animation : nullptr;
    if (!self->enabled)
        return;
    if (animation && self->charClass &&
        CAnimationComponent_FindTrackByNameHash(animation, self->charClass->track.data->Key()))
        return;

    UnkPayload_l802244 payload;
    if (animation && self->animationName.data != &g_string_pool->empty && self->startFrame > -0.001f) {
        ActionBlendTime time = ActionInsertRequest::DefaultTime();
        u32 mask = base::global::timeline::AllLayers().bits;
        ActionInsertRequest request(self->animationName.data->Key(), time,
                                    AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, self->startFrame}, 2, mask);
        CAnimationComponent_SendActionRequestRecordToTrack(
            animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    }
}
