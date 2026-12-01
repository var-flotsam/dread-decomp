// Copies of fn_7100c07eb0 (src/game_aca57c/fn_7100d82864.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_710105d328.
// Handlers taking reflected values and returning a status record {0, 0, 2, 1}: calls with a
// value and an optional pointer, a bounds reset over point lists, a string-id array copy and
// erasing an element of an array of 0x58-byte polymorphic records.
#include <new>
#include <utility>

#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/SCameraRailNode.h"
#include "game/SLogicPathNode.h"
#include "game/UnkCopyEntry.h"
#include "game/UnkCopyOwner.h"
#include "game/UnkInsertOwner.h"
#include "game/UnkSetStatus.h"
#include "game/UnkValueArg.h"
#include "game/UnkValueHolder.h"
#include "game/UnkValueType.h"
#include "types.h"

using base::UnkStrIdMember;

static inline UnkSetStatus Done() {
    UnkSetStatus status;
    status.field_0x0 = 0;
    status.field_0x8 = 0;
    status.field_0x10 = 2;
    status.field_0x14 = 1;
    return status;
}

struct UnkArgObj;

// NON_MATCHING(minor): the source iterator and the pool pointer swap registers.

// Resets the bounds to empty, then grows them by each point of each list (projected by
// fn_710007b430).
struct UnkVec2_710105d328 {
    f32 x, y;
};
struct UnkVec3 {
    f32 x, y, z;
};

struct UnkPointList {
    UnkVec3* points;
    u32 count;
    u8 unk_0xc[0x54];
};

struct UnkBoundsOwner_710105d328 {
    u8 unk_0x0[0x6028];
    UnkPointList* lists;
    u8 unk_0x6030[0x8];
    u32 count;
    u8 unk_0x603c[0x30c];
    UnkVec2_710105d328 min, max;
};

static inline UnkVec2_710105d328 Min(UnkVec2_710105d328 a, UnkVec2_710105d328 b) {
    UnkVec2_710105d328 r;
    r.x = a.x < b.x ? a.x : b.x;
    r.y = a.y < b.y ? a.y : b.y;
    return r;
}
static inline UnkVec2_710105d328 Max(UnkVec2_710105d328 a, UnkVec2_710105d328 b) {
    UnkVec2_710105d328 r;
    r.x = a.x > b.x ? a.x : b.x;
    r.y = a.y > b.y ? a.y : b.y;
    return r;
}

// NON_MATCHING(minor): the comparisons of each point are scheduled differently.

// An array of 0x58-byte records (destroyed through the vtable; moved inline, the member at
// 0x18 out of line). Erasing at the index given destroys it and moves the rest down.
// The callback set of include/game/UnkCallbackSetVector.h (its move constructor), seen as bytes.
struct UnkCallbackSet_7101a20950_0105d328 {
    u8 unk_0x0[0x40];
    UnkCallbackSet_7101a20950_0105d328(UnkCallbackSet_7101a20950_0105d328&& other);  // fn_71002458a4
};

struct UnkRecord58_710105d328 {
    virtual void vf_0x0();
    virtual ~UnkRecord58_710105d328();
    u64 field_0x8;
    u32 field_0x10;
    UnkCallbackSet_7101a20950_0105d328 field_0x18;

    UnkRecord58_710105d328(UnkRecord58_710105d328&& other)
        : field_0x8(other.field_0x8), field_0x10(other.field_0x10), field_0x18(std::move(other.field_0x18)) {}
};

struct UnkRecordArray_710105d328 {
    u8 unk_0x0[0x8];
    UnkRecord58_710105d328* data;
    u32 count;
};

__attribute__((always_inline)) static inline UnkSetStatus EraseAt(UnkValueHolder* holder, UnkValueArg* const* arg) {
    UnkRecordArray_710105d328* a = reinterpret_cast<UnkRecordArray_710105d328*>(holder->owner);
    u32 index = (*arg)->Get<u32>();
    if (a->count > index) {
        a->data[index].~UnkRecord58_710105d328();
        for (u64 i = index; i < a->count - 1; ++i) {
            new (&a->data[i]) UnkRecord58_710105d328(std::move(a->data[i + 1]));
            a->data[i + 1].~UnkRecord58_710105d328();
        }
        --a->count;
    }
    return Done();
}

// NON_MATCHING(minor): the original addresses the moved records from the next one (and loads
// the vtable later); one instruction shorter here.
// NON_MATCHING(minor): as fn_7100c07f58.

struct UnkInsertTarget;

UnkSetStatus fn_710105d328(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    UnkInsertOwner* owner = reinterpret_cast<UnkInsertOwner*>(holder->owner);
    const UnkValueArg* args = *arg;
    u32 value = args[0].Get<u32>();
    const UnkArgObj* obj = args[1].GetPtr<UnkArgObj>();
    fn_710106146c(reinterpret_cast<UnkInsertTarget*>(&owner->target), obj, value);
    owner->dirty = true;
    return Done();
}
