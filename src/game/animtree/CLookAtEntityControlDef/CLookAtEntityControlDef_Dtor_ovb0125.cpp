// animtree::CLookAtEntityControlDef's unit (tools/tu_map.py unit 417): the deleting destructor of the
// three-level look-at definition (fn_71002e5c40; each level resets its vtable and releases its string id,
// 0x40, 0x10 and 0x8, the last without resetting it since the object is freed) and the copy assignment of
// its record (fn_71002e6134: the three string ids with CStrId's copy assignment, the words between them
// copied plainly).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/animtree/CAnimatedNodeDef.h"
#include "game/animtree/CBoneControlDef.h"
#include "game/animtree/CLookAtEntityControlDef.h"
#include <new>
#include "types.h"

// Deleting destructor of the three-level look-at definition (vtables g_unk_7101a21ef0,
// g_unk_7101a21af8, g_unk_7101a21718): each level resets its vtable and releases its string id
// (0x40, 0x10, 0x8); the last id is not reset to the empty string since the object is freed.

using base::global::CStrId;
using base::global::StringPool;

struct UnkLookAtDef_ovb0125 {
    void** vtable;
    CStrId sName;
    CStrId sBone;
    u8 unk_0x18[0x28];
    CStrId sEntity;
};

void CLookAtEntityControlDef_DestroyAndDelete(UnkLookAtDef_ovb0125* self) {
    self->vtable = g_unk_7101a21ef0 + 2;
    self->sEntity.Reset();
    self->vtable = g_unk_7101a21af8 + 2;
    self->sBone.Reset();
    self->vtable = g_unk_7101a21718 + 2;
    if (StringPool* pool = g_string_pool) {
        base::global::StringPoolEntry* data = self->sName.data;
        if (data && data != &pool->empty) {
            --data->ref_count;
            if (self->sName.data->ref_count == 0)
                StringPool_Release(pool, self->sName.data);
        }
    }
    operator delete(self);
}

using base::global::CStrId;

struct UnkRecordBase_ovb0125 {
    void** vtable;
    CStrId sName;

    UnkRecordBase_ovb0125& operator=(const UnkRecordBase_ovb0125& other) {
        sName = other.sName;
        return *this;
    }
};

struct UnkBoneRecord_ovb0125 : UnkRecordBase_ovb0125 {
    CStrId sBone;
    s32 eSpace;
    bool bAdditive;
    bool bApplyTranslation;
    f32 fBlendInTime;
    f32 fBlendOutTime;

    inline UnkBoneRecord_ovb0125& operator=(const UnkBoneRecord_ovb0125& other) = default;
};

struct UnkLookAtPosRecord_ovb0125 : UnkBoneRecord_ovb0125 {
    f32 fMinAttAngle;
    f32 fMaxAttAngle;
    f32 fWorldOffsetAngZ;
    s32 eLookAxis;
    s32 eUpAxis;

    inline UnkLookAtPosRecord_ovb0125& operator=(const UnkLookAtPosRecord_ovb0125& other) = default;
};

struct UnkLookAtRecord_ovb0125 : UnkLookAtPosRecord_ovb0125 {
    CStrId sEntity;
};

UnkLookAtRecord_ovb0125* fn_71002e6134(UnkLookAtRecord_ovb0125* self, const UnkLookAtRecord_ovb0125* other) {
    static_cast<UnkLookAtPosRecord_ovb0125&>(*self) = *other;
    self->sEntity = other->sEntity;
    return self;
}
