// Handlers taking reflected values and returning a status record {0, 0, 2, 1}: calls with a
// value and an optional pointer, a bounds reset over point lists, a string-id array copy and
// erasing a node of an array of camera-rail nodes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkCopiedRailNode.h"
#include "game/UnkCopyEntry.h"
#include "game/UnkCopyOwner.h"
#include "game/UnkInsertOwner.h"
#include "game/UnkRecordArray.h"
#include "game/UnkSetStatus.h"
#include "game/UnkTimelineComponent.h"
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

UnkSetStatus CEntity_InvokeStartTimeline(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    const UnkValueArg* args = *arg;
    fn_7100d7c828(reinterpret_cast<UnkActor*>(holder->owner), args[0].GetPtr<u64>(), args[1].Get<bool>());
    return Done();
}

static inline UnkTimelineComponent* Timeline(UnkActor* actor) {
    return static_cast<UnkTimelineComponent*>(actor->field_0x2e8);
}

UnkSetStatus fn_7100d82918(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    const UnkValueArg* args = *arg;
    UnkActor* owner = reinterpret_cast<UnkActor*>(holder->owner);
    const u64* id = args[0].GetPtr<u64>();
    if (Timeline(owner) && fn_7100a2c13c(Timeline(owner), id))
        fn_7100a2b7b8(Timeline(owner), id);
    return Done();
}

// NON_MATCHING(minor): the source iterator and the pool pointer swap registers.
UnkSetStatus fn_7100e6e850(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    UnkCopyOwner* owner = reinterpret_cast<UnkCopyOwner*>(holder->owner);
    UnkCopyEntry* d = owner->dst;
    for (UnkStrIdMember* s = owner->src; s != owner->src + owner->count; ++s) {
        d->id = *s;
        ++d;
    }
    return Done();
}

// Resets the bounds to empty, then grows them by each point of each list (projected by
// fn_710007b430).
using UnkVec2 = base::math::CVector2D;
using UnkVec3 = base::math::CVector3D;

struct UnkPointList {
    UnkVec3* points;
    u32 count;
    u8 unk_0xc[0x54];
};

struct UnkBoundsOwner {
    u8 unk_0x0[0x6028];
    UnkPointList* lists;
    u8 unk_0x6030[0x8];
    u32 count;
    u8 unk_0x603c[0x30c];
    UnkVec2 min, max;
};

static inline UnkVec2 Min(UnkVec2 a, UnkVec2 b) {
    UnkVec2 r;
    r.x = a.x < b.x ? a.x : b.x;
    r.y = a.y < b.y ? a.y : b.y;
    return r;
}
static inline UnkVec2 Max(UnkVec2 a, UnkVec2 b) {
    UnkVec2 r;
    r.x = a.x > b.x ? a.x : b.x;
    r.y = a.y > b.y ? a.y : b.y;
    return r;
}

// NON_MATCHING(minor): the comparisons of each point are scheduled differently.
UnkSetStatus fn_7100e51c54(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    UnkBoundsOwner* owner = reinterpret_cast<UnkBoundsOwner*>(holder->owner);
    owner->min.x = 3.4028235e38f;
    owner->min.y = 3.4028235e38f;
    owner->max.x = -3.4028235e38f;
    owner->max.y = -3.4028235e38f;
    for (UnkPointList* l = owner->lists, *e = l + owner->count; l != e; ++l) {
        for (UnkVec3 *p = l->points, *pe = p + l->count; p != pe; ++p) {
            UnkVec2 v;
            fn_710007b430(&v, p);
            owner->min = Min(owner->min, v);
            owner->max = Max(owner->max, v);
        }
    }
    return Done();
}

// An owner's array of camera-rail nodes (include/game/UnkCopiedRailNode.h). Erasing at the index given destroys
// that node and moves each later one down one.
static inline void EraseAt(UnkRecordArray* nodes, u32 index) {
    if (index >= nodes->count)
        return;
    nodes->data[index].Destroy();
    for (u64 i = index; i < nodes->count - 1; ++i) {
        UnkCopiedRailNode* node = &nodes->data[i];
        UnkCopiedRailNode* next = node + 1;
        next->MoveTo(node);
        (&nodes->data[i] + 1)->Destroy();
    }
    nodes->count = nodes->count - 1;
}

static inline UnkSetStatus EraseNode(UnkValueHolder* holder, UnkValueArg* const* arg) {
    EraseAt(reinterpret_cast<UnkRecordArray*>(holder->owner), (*arg)->Get<u32>());
    return Done();
}

UnkSetStatus fn_7100c07f58(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    return EraseNode(holder, arg);
}
UnkSetStatus fn_7100c08060(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    return EraseNode(holder, arg);
}

struct UnkInsertTarget;

UnkSetStatus SCameraSubRail_InvokeInsertElement(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    UnkInsertOwner* owner = reinterpret_cast<UnkInsertOwner*>(holder->owner);
    const UnkValueArg* args = *arg;
    u32 value = args[0].Get<u32>();
    const UnkArgObj* obj = args[1].GetPtr<UnkArgObj>();
    fn_7100c0c10c(reinterpret_cast<UnkInsertTarget*>(&owner->target), obj, value);
    owner->dirty = true;
    return Done();
}
