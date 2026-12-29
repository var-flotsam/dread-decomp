// Assignment operator of a record of three string ids and 36 bytes of other data: the first id is copied,
// the other two are moved (the source keeps the empty id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkMovedStrId_2e6288 : CStrId {
    UnkMovedStrId_2e6288& operator=(UnkMovedStrId_2e6288&& other) {
        ReleaseAndTake(other);
        return *this;
    }
};

struct UnkRecordBase_2e6288 {
    u64 field_0x0;
    CStrId sName;

    UnkRecordBase_2e6288& operator=(const UnkRecordBase_2e6288& other) {
        sName = other.sName;
        return *this;
    }
};

struct UnkBoneRecord_2e6288 : UnkRecordBase_2e6288 {
    UnkMovedStrId_2e6288 sBone;
    s32 eSpace;
    bool bAdditive;
    bool bApplyTranslation;
    f32 fBlendInTime;
    f32 fBlendOutTime;

    inline UnkBoneRecord_2e6288& operator=(UnkBoneRecord_2e6288&& other) = default;
};

struct UnkLookAtRecord_2e6288 : UnkBoneRecord_2e6288 {
    f32 fMinAttAngle;
    f32 fMaxAttAngle;
    f32 fWorldOffsetAngZ;
    s32 eLookAxis;
    s32 eUpAxis;

    inline UnkLookAtRecord_2e6288& operator=(UnkLookAtRecord_2e6288&& other) = default;
};

struct UnkRecord_2e6288 : UnkLookAtRecord_2e6288 {
    CStrId sEntity;
};

UnkRecord_2e6288* fn_71002e6288(UnkRecord_2e6288* self, UnkRecord_2e6288* other) {
    static_cast<UnkLookAtRecord_2e6288&>(*self) = static_cast<UnkLookAtRecord_2e6288&&>(*other);
    self->sEntity.ReleaseAndTake(other->sEntity);
    return self;
}
