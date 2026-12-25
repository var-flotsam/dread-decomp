// CSamusAnalogAimMovementState::CParams's unit (tools/tu_map.py unit 1456): the key of one of two string ids
// of the game manager's id table (game/UnkGameManagerIdTable.h), +0xcb0 when the owner's flag (+0x38, its
// +0x3a8) is set, +0xfd8 otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

struct UnkAimParamsOwner_ovb0115 {
    u8 pad_0x0[0x3a8];
    bool field_0x3a8;
};

struct UnkAimParams_ovb0115 {
    u8 pad_0x0[0x38];
    UnkAimParamsOwner_ovb0115* owner;
};

static inline const CStrId& FlagSetId_ovb0115() { return GameManagerIdTable().field_0xcb0; }
static inline const CStrId& FlagClearId_ovb0115() { return GameManagerIdTable().field_0xfd8; }

bool fn_710098f8a0(UnkAimParams_ovb0115* self, void** out) {
    const CStrId& id = self->owner->field_0x3a8 ? FlagSetId_ovb0115() : FlagClearId_ovb0115();
    // The caller's word takes the key.
    *out = reinterpret_cast<void*>(id.data->Key());
    return true;
}
