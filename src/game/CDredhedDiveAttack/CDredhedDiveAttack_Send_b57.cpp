// CDredhedDiveAttack's unit (tools/tu_map.py): sends the owner's (+0x8) sub-object at +0x220 a u32 under
// the hash passed in (refl_SendActionToTrack, base/reflection/UnkReflStatics.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkDredhedSendOwner_b57 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkDredhedSend_b57 {
    u8 pad_0x0[0x8];
    UnkDredhedSendOwner_b57* owner;
};

void fn_71004e5c60(UnkDredhedSend_b57* self, u64 hash, const u32* value) {
    void* target = self->owner->field_0x220;
    if (target) {
        base::reflection::refl_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, *value, &g_action_blend_time_default,
                                       &g_anim_time_ref_start);
    }
}
