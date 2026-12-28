// CDredhedDiveAttack's unit: whether the id the owner's animation component holds under the usual track
// kind is one of the two dive ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkDredhedOwner_l4e5d74 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;

    bool IsDiving() const {
        if (field_0x220) {
            CStrId id = *fn_7101177ae8(field_0x220, 0xf4061ff25a2163d6);
            u64 key = id.data->Key();
            if (key == 0x80486e0c85027bfd || key == 0x3449ef4cb8152ea6)
                return true;
        }
        return false;
    }
};

struct UnkDredhedDiveAttack_l4e5d74 {
    u8 pad_0x0[0x8];
    UnkDredhedOwner_l4e5d74* owner;
};

bool fn_71004e5d74(UnkDredhedDiveAttack_l4e5d74* self) {
    return self->owner->IsDiving();
}
