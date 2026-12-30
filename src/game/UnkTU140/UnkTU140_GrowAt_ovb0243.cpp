// Unit 140 of tools/tu_map.py (see game/UnkSceneObject.h): the colour at an index of a colour array,
// growing the array first when the index is past its end (CRntVector::GrowAt). The new colours are
// zeroed; the old ones are copied over member by member (UnkVector4D's own constructors).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSceneObject.h"

using base::math::UnkVector4D;

// GrowAt inlined whole (flatten): the original's out-of-line GrowAt copy for this array.
__attribute__((flatten)) base::math::CVector4D* fn_7100149230(base::global::CRntVector<UnkVector4D>* self, u32 index) {
    return &self->GrowAt(index);
}
