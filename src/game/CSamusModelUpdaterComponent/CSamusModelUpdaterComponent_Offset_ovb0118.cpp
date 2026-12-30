// CSamusModelUpdaterComponent's unit (tools/tu_map.py): fn_710093ab9c, the model offset: while the
// owner's animation has a CCharClassApplyGhostDashModelOffsetTrack record with a positive offset and the
// game manager has its ability (fn_7100df554c), the ability's offset (fn_7100313074) for what is left of
// the track's span; plus the height at +0x5324 of the owner's +0x208.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassApplyGhostDashModelOffsetTrack.h"
#include "types.h"

struct UnkAbility;
base::math::Vector3 fn_7100313074(UnkAbility* ability, f32 amount);

struct UnkSamusModelOffset_ovb0118 {
    u8 pad_0x0[0x5324];
    f32 height;  // 0x5324
};

struct UnkSamusModelUpdater_ovb0118 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

void CSamusModelUpdaterComponent_GetModelOffset(UnkSamusModelUpdater_ovb0118* self, base::math::Vector3* offset) {
    if (self->owner->field_0x220) {
        UnkTrackQuery query;
        query.cls = fn_7100cebf38();
        query.result = nullptr;
        query.value = -1.0f;
        fn_710117b08c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), &query);
        auto* track = static_cast<CCharClassApplyGhostDashModelOffsetTrack*>(query.result);
        if (track && track->fDistance > 0.0f) {
            if (UnkAbility* ability = fn_7100df554c(g_unk_7101d47310)) {
                f32 t =
                    fn_7101177f58(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xf4061ff25a2163d6);
                track = static_cast<CCharClassApplyGhostDashModelOffsetTrack*>(query.result);
                f32 remaining = 1.0f - (t - track->start) / (track->end - track->start);
                *offset = fn_7100313074(ability, track->fDistance * remaining);
            }
        }
    }
    if (UnkSamusModelOffset_ovb0118* extra = static_cast<UnkSamusModelOffset_ovb0118*>(self->owner->field_0x208))
        offset->y += extra->height;
}
