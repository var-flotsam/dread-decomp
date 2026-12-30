// Assignment operator of a record of two string ids and 16 bytes of other data (after a first word
// that isn't copied): the first id is copied, the second is moved (the source keeps the empty id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/UnkTakenStrId.h"
#include "game/animtree/UnkAnimTreeElementDef_71002e1dc0.h"
#include "types.h"

struct UnkRecord_2e1dc0 : UnkAnimTreeElementDef_71002e1dc0 {
    UnkTakenStrId sBone;
    s32 eSpace;
    bool bAdditive;
    bool bApplyTranslation;
    f32 fBlendInTime;
    f32 fBlendOutTime;

    inline UnkRecord_2e1dc0& operator=(UnkRecord_2e1dc0&& other) = default;
};

UnkRecord_2e1dc0* fn_71002e1dc0(UnkRecord_2e1dc0* self, UnkRecord_2e1dc0* other) {
    if (self != other)
        *self = static_cast<UnkRecord_2e1dc0&&>(*other);
    return self;
}
