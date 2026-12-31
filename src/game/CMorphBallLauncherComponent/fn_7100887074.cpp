// CMorphBallLauncherComponent's unit: drops the two held references (+0x310, +0x318), sends the owner's
// animation (+0x220) one request, then, unless the flag at +0x300 is set, a second one and sets the track's
// speed from +0x308; finally gives the owner's timeline one or two keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::RefCounted;

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ae88;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ae90;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ae98;

struct UnkMblParams_l887074 {
    u8 pad_0x0[0x64];
    u32 field_0x64;
};

struct UnkMblTrack_l887074 {
    u8 pad_0x0[0x164];
    u32 field_0x164;
    bool field_0x168;
};

struct UnkMorphBallLauncher_l887074 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x300 - 0x38];
    bool field_0x300;
    UnkMblParams_l887074* params;  // 0x308
    RefCounted* field_0x310;
    RefCounted* field_0x318;
};
static_assert(__builtin_offsetof(UnkMorphBallLauncher_l887074, field_0x318) == 0x318, "layout");

static inline void Release(RefCounted*& ref) {
    if (RefCounted* held = ref) {
        if (--held->ref_count == 0)
            held->Delete();
        ref = nullptr;
    }
}

void fn_7100887074(UnkMorphBallLauncher_l887074* self, s32 kind) {
    Release(self->field_0x310);
    Release(self->field_0x318);

    // Every local at function scope: none of their stack slots is shared, as in the original.
    base::reflection::UnkReflTypeIdArg mode, mask, mode2, mask2;
    void* animation = self->owner->field_0x220;
    mode.id = 0;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, 0x6909d27d2c787fba, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                  &mask);

    if (!self->field_0x300) {
        const u64 kind2 = 0x71b15e29dc542a11;
        void* animation2 = self->owner->field_0x220;
        mode2.id = 0;
        mask2.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation2, 0x190088acaa81dde2, kind2, &mode2, &g_action_blend_time_default, &g_anim_time_ref_start,
                      &mask2);
        UnkMblTrack_l887074* track =
            reinterpret_cast<UnkMblTrack_l887074*>(CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, kind2));
        track->field_0x164 = self->params->field_0x64;
        track->field_0x168 = true;
        fn_7100d7c828(self->owner, &g_unk_710164ae88, false);
    } else if (kind != 5) {
        fn_7100d7c828(self->owner, &g_unk_710164ae90, false);
    }
    fn_7100d7c828(self->owner, &g_unk_710164ae98, false);
}
