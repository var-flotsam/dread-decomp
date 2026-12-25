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

struct UnkLookAtPair_ovb0125 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkLookAtRecord_ovb0125 {
    void** vtable;
    CStrId sName;
    CStrId sBone;
    UnkLookAtPair_ovb0125 field_0x18;
    UnkLookAtPair_ovb0125 field_0x28;
    u32 field_0x38;
    u32 pad_0x3c;
    CStrId sEntity;
};

UnkLookAtRecord_ovb0125* fn_71002e6134(UnkLookAtRecord_ovb0125* self, const UnkLookAtRecord_ovb0125* other) {
    self->sName = other->sName;
    self->sBone = other->sBone;
    self->field_0x18 = other->field_0x18;
    __builtin_memcpy(&self->field_0x28, &other->field_0x28, 0x14);
    self->sEntity = other->sEntity;
    return self;
}
