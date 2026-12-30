// Assignment operator of a record of two string ids and 16 and 20 bytes of other data (after a first word
// that isn't copied): the first id is copied, the second is moved (the source keeps the empty id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/UnkTakenStrId.h"
#include "game/animtree/UnkAnimTreeElementDef_71002e1dc0.h"
#include "types.h"

struct UnkBoneRecord_2e788c : UnkAnimTreeElementDef_71002e1dc0 {
    UnkTakenStrId sBone;
    s32 eSpace;
    bool bAdditive;
    bool bApplyTranslation;
    f32 fBlendInTime;
    f32 fBlendOutTime;

    inline UnkBoneRecord_2e788c& operator=(UnkBoneRecord_2e788c&& other) = default;
};

struct UnkRecord_2e788c : UnkBoneRecord_2e788c {
    f32 fMinAttAngle;
    f32 fMaxAttAngle;
    f32 fWorldOffsetAngZ;
    s32 eLookAxis;
    s32 eUpAxis;

    inline UnkRecord_2e788c& operator=(UnkRecord_2e788c&& other) = default;
};

UnkRecord_2e788c* fn_71002e788c(UnkRecord_2e788c* self, UnkRecord_2e788c* other) {
    if (self != other)
        *self = static_cast<UnkRecord_2e788c&&>(*other);
    return self;
}
