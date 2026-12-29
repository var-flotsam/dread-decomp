// The CScorpiusAIComponent unit: sends 0xea4b14555468f96a under kind 0x722b01c64fe0ffe0 to the
// owner's sub-object at +0x220 with mode 1, its first descriptor a local record (-1, then `value`
// and 1) in place of the global one (otherwise as UnkSpitSend, src/game_s2/UnkSpitSend.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/UnkSentFloat.h"
#include "types.h"

struct UnkScorpiusOwner_b56a3 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkScorpiusAI_b56a3 {
    u8 pad_0x0[0x30];
    UnkScorpiusOwner_b56a3* owner;
};

struct UnkScorpiusArg_b56a3 {
    s64 field_0x0;
    UnkSentFloat value;

    UnkScorpiusArg_b56a3(UnkSentFloat v) : field_0x0(-1), value(v) {}
};

static inline UnkSentFloat MakeFloat_b56a3(f32 value) {
    UnkSentFloat v;
    v.value = value;
    v.kind = 1;
    return v;
}

void fn_7100697f44(UnkScorpiusAI_b56a3* self, f32 value) {
    void* target = self->owner->field_0x220;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 1;
    UnkScorpiusArg_b56a3 arg(MakeFloat_b56a3(value));
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, 0xea4b14555468f96a, 0x722b01c64fe0ffe0, &mode, &arg, &g_anim_time_ref_start, &mask);
}
