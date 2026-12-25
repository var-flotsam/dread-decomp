// CCharClassFXLinkEvent's unit (tools/tu_map.py unit 1790): plays the event's linked effect on an actor
// whose effects component has the named effect, with the event's offset, rotation and extra name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/CVector.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkFXHasValuesOwner;
bool fn_7101156c00(UnkFXHasValuesOwner*, u64);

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

// Links the effect to the part at the offset and rotation, passing the extra name's text.
inline void LinkEffect(UnkWorld* effects, UnkPart* part, u32 linkType, CVector3D offset, CVector3D rotation,
                       const CStrId& additional) {
    fn_710115217c(effects, part, 0, linkType, &CStrId::Empty(), offset, rotation,
                  const_cast<char*>(additional.Text()));
}

// Plays the event's effect on the part it names, at the given offset and rotation.
inline void PlayLinkedEffect(const UnkFXLinkEvent_lbb2b34* self, UnkWorld* effects, CVector3D offset,
                             CVector3D rotation) {
    UnkPart* part = fn_7101152b90(effects, self->sName.data->string.key);
    LinkEffect(effects, part, self->eLinkType, offset, rotation, self->sAdditional);
}

void fn_7100bb2b34(UnkFXLinkEvent_lbb2b34* self, UnkFXLinkOwner_lbb2b34** owner) {
    if (!*owner)
        return;
    UnkWorld* effects = (*owner)->effects;
    if (!effects)
        return;
    if (!fn_7101156c00(reinterpret_cast<UnkFXHasValuesOwner*>(effects), self->sName.data->string.key))
        return;
    PlayLinkedEffect(self, effects, self->vOffset, self->vRotation);
}
