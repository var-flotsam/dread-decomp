// CAnimationComponent's unit (tools/tu_map.py): the destructor of the component's state that
// fn_71011757f4 constructs (the layout is that file's).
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
#include "game/PropertyBag.h"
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

void fn_7101175a94(UnkAnimState_l1757f4* self) {
    self->vtable = g_unk_7101cb46c0 + 2;
    self->pool.~UnkPoolList();
    self->listeners.~UnkAnimListenerSet_l1757f4();
    fn_710002f67c(self->field_0x380);
    fn_710002f67c(self->field_0x2d0);
    self->name_b.~CStrId();
    self->name_a.~CStrId();
    fn_710050e8e4(reinterpret_cast<PropertyBag*>(&self->field_0x80));
    self->resources.Free();
    UnkAnimOwned_l1757f4* owned = self->owned;
    self->owned = nullptr;
    if (owned)
        owned->vf_0x10();
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}
