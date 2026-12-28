// In the CSamusMagnetGloveMovementState::CParams unit: the track requests of the surface kind at +0x1c0
// (wall, ceiling, ...): fn_71009ac4ac takes the id from the table g_unk_710164b3f8; fn_71009ac5f8 the id from
// g_unk_710164b410 with its own time, then lets the current CCharClassToRelaxTrack fill it in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTrackOwner_ovb0082.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "types.h"

// The request these start from: no action, the default time and start, insert flag bit 0 and the mask of all
// timeline layers.
static inline ActionInsertRequest DefaultRequest_ovb0082() {
    ActionInsertRequest params(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
    params.insertFlags.bits = 1;
    return params;
}

struct UnkMagnetTrackState_ovb0082 {
    u8 unk_0x0[0x30];
    UnkTrackOwner_ovb0082* owner;  // 0x30
    u8 unk_0x38[0x188];
    s32 surface;  // 0x1c0
};

extern const s64 g_unk_710164b3f8[3] __attribute__((visibility("hidden")));
extern const s64 g_unk_710164b410[3] __attribute__((visibility("hidden")));

ActionInsertRequest fn_71009ac4ac(UnkMagnetTrackState_ovb0082* self) {
    ActionInsertRequest params = DefaultRequest_ovb0082();
    if (static_cast<u32>(self->surface) <= 2)
        params.action = g_unk_710164b3f8[self->surface];
    return params;
}

ActionInsertRequest fn_71009ac5f8(UnkMagnetTrackState_ovb0082* self) {
    ActionInsertRequest params = DefaultRequest_ovb0082();
    if (static_cast<u32>(self->surface) <= 2) {
        params.action = g_unk_710164b410[self->surface];
        params.time.bone_mask_id = kNoBoneMask;
        params.time.time.value = 0.4f;
        params.time.time.unit = kAnimTimeSeconds;
    }
    UnkTrackQuery query = {fn_7100d28cc8(), nullptr, -1.0f};
    if (fn_710117b08c(self->owner->animation, &query))
        reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(&params);
    return params;
}
