// CAnimationComponent's unit (tools/tu_map.py): a constructor of the component's state (the
// component base, lists, streams, two empty string ids, the listener lists at +0x430 and a pool
// list at +0x4c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/core/CAsset.h"
#include "base/UnkHashStream.h"
#include "base/UnkInitRecord_0x5c.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CComponent.h"
#include "game/UnkAnimListenerSet_l1757f4.h"
#include "game/UnkAnimOwned_l1757f4.h"
#include "game/UnkAnimState_l1757f4.h"
#include "game/UnkComponent.h"
#include "game/UnkResourceRef_l1757f4.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU39.h"
#include "game/UnkVtableHolder_l1757f4.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkStruct_71007142e8;

static_assert(__builtin_offsetof(UnkAnimState_l1757f4, stream) == 0xa8, "layout");
static_assert(__builtin_offsetof(UnkAnimState_l1757f4, field_0x2b4) == 0x2b4, "layout");
static_assert(__builtin_offsetof(UnkAnimState_l1757f4, listeners) == 0x430, "layout");
static_assert(__builtin_offsetof(UnkAnimState_l1757f4, pool) == 0x4c0, "layout");

// An empty string id: the default constructor, inlined.
static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_71011757f4(UnkAnimState_l1757f4* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101cb46c0 + 2;
    self->owned = nullptr;
    new (&self->resources) CRntVector<UnkResourceRef_l1757f4>(0x58);
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    new (&self->field_0x80) CRntVector<void*>(0x3d);
    fn_710007be8c(&self->stream, 0x3d, nullptr);
    new (&self->field_0xe0) CRntVector<void*>(0x3d);
    fn_71007142e8(reinterpret_cast<UnkStruct_71007142e8*>(self->field_0x108));
    fn_71007142e8(reinterpret_cast<UnkStruct_71007142e8*>(self->field_0x178));
    fn_71007142e8(reinterpret_cast<UnkStruct_71007142e8*>(self->field_0x1e8));
    fn_7100025624(self->record);
    self->field_0x2b4 = 0;
    InitEmptyStrId(&self->name_a);
    InitEmptyStrId(&self->name_b);
    self->field_0x2c8 = 0;
    fn_710002f4e4(self->field_0x2d0);
    fn_710002f4e4(self->field_0x380);
    new (&self->listeners) UnkAnimListenerSet_l1757f4();
    self->field_0x4b8 = 0;
    self->field_0x4ba = 0;
    fn_710117b794(&self->pool, 0x13, 0, 0x13, nullptr);
}
