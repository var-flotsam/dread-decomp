// Constructor: runs the base constructor, sets the vtable, makes the string id at 0x30 the empty
// string (creating the pool first when there is none), clears the state at 0x39..0x48, builds the
// sub-object at 0x50 and clears the trailing record at 0x12ad8 (a pair of words and a byte).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CGoToPointAction.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkTrailer {
    u64 field_0x0;
    u64 field_0x8;
    u8 field_0x10;
};

struct UnkNode_37fe18 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    base::global::CStrId field_0x30;
    u8 pad_0x38;
    u8 bUpdateEachTick;
    u8 pad_0x3a[2];
    base::math::CVector3D field_0x3c;
    bool field_0x48;
    u8 pad_0x49[7];
    u8 field_0x50[0x12a88];
    UnkTrailer field_0x12ad8;
};

void fn_710037fe18(UnkNode_37fe18* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a25e50 + 2;
    self->field_0x30.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x30.data = &g_string_pool->empty;
    self->bUpdateEachTick = 0;
    self->field_0x3c = {};
    self->field_0x48 = false;
    fn_71002acfe4(self->field_0x50);
    self->field_0x12ad8.field_0x10 = 0;
    self->field_0x12ad8.field_0x0 = 0;
    self->field_0x12ad8.field_0x8 = 0;
}
