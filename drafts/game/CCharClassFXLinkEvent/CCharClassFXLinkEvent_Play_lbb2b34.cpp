// CCharClassFXLinkEvent's unit (tools/tu_map.py unit 1790): plays the event's linked effect on an actor
// whose effects component has the named effect, with the event's offset, rotation and extra name.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/CVector.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

bool fn_7101156c00(UnkWorld* world, u64 hash);

struct UnkFXLinkEvent_lbb2b34 {
    void* vtable;
    u32 field_0x8;
    CStrId sName;
    u32 eLinkType;
    CStrId field_0x20;
    CVector3D vOffset;
    CVector3D vRotation;
    CStrId sAdditional;
};

struct UnkFXLinkOwner_lbb2b34 {
    u8 pad_0x0[0x280];
    UnkWorld* effects;
};

// Plays the event's effect on the part it names, at the given offset and rotation.
inline void PlayLinkedEffect(UnkFXLinkEvent_lbb2b34* self, UnkWorld* effects, CVector3D offset, CVector3D rotation) {
    UnkPart* part = fn_7101152b90(effects, self->sName.data->string.key);
    const CVector3D placedOffset = offset;
    const CVector3D placedRotation = rotation;
    fn_710115217c(effects, part, 0, self->eLinkType, &CStrId::Empty(), placedOffset, placedRotation,
                  const_cast<char*>(self->sAdditional.Text()));
}

void fn_7100bb2b34(UnkFXLinkEvent_lbb2b34* self, UnkFXLinkOwner_lbb2b34** owner) {
    if (!*owner)
        return;
    UnkWorld* effects = (*owner)->effects;
    if (!effects)
        return;
    if (!fn_7101156c00(effects, self->sName.data->string.key))
        return;
    PlayLinkedEffect(self, effects, self->vOffset, self->vRotation);
}
