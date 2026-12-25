// CSamusAirMovementState unit (unit 1455 of tools/tu_map.py): fills a transition description. When
// the owner's (+0x30) animation component (+0x220) plays a CCharClassInstantMorphballConversionTrack,
// the target is a fixed state hash with the global blend setting g_anim_time_ref_from_playing_fraction and the flag at
// +0x30 set; otherwise the target is the key of the id table's "fall2mb" string id (+0xfd8).
// Returns true either way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkAirOwner_b52 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkAirState_b52 {
    u8 pad_0x0[0x30];
    UnkAirOwner_b52* owner;
};

// The request and a flag after it.
struct UnkAirTransition_b52 {
    ActionInsertRequest request;
    bool flag_0x30;
};
static_assert(__builtin_offsetof(UnkAirTransition_b52, flag_0x30) == 0x30, "layout");

bool fn_710098d790(UnkAirState_b52* self, UnkAirTransition_b52* out) {
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, fn_7100d14d38())) {
        out->request.start = g_anim_time_ref_from_playing_fraction;
        out->request.action = 0x75960bf29f3f6c1dull;
        out->flag_0x30 = true;
        return true;
    }
    out->request.action = GameManagerIdTable().field_0xfd8.data->Key();
    return true;
}
