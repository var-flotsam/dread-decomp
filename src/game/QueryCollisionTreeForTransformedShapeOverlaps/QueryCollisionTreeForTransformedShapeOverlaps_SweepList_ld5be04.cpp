// Unit 2510 (collision world): a shape placed by a transform and swept by a 2D offset against every collider of a
// sub-tree's plain list, keeping those whose layers and bounds overlap it and adding their results.
// Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVisitResult_b0040.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

UnkColliderResult fn_7100d58ab4(void* a, void* b, ReflectedObject* obj, void* c, void* d, u32 layers, void* e,
                                bool flag);

static inline void InitSkip() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4780)) {
            g_unk_71726a4778.value = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
}

static inline bool Overlaps(const UnkBvhCollider* c, const UnkBox* box) {
    return c->bounds.max.x >= box->min.x && c->bounds.min.x <= box->max.x && c->bounds.max.y >= box->min.y &&
           c->bounds.min.y <= box->max.y;
}

// The colliders of the list, one by one: those on the mask's layers (other than the shape itself) whose bounds
// overlap `bounds` are tested against `shape` placed by `xf` and moved by `delta`. Stops early once a test asks to.
UnkFlags UnkSubTree::Query(UnkFlags flags, const UnkMtx44* xf, const Vec2* delta, UnkShape* shape, u32 mask,
                           const UnkBox* bounds, void* arg, bool flag) {
    UnkFlags result(flags);
    UnkBvhEntry** end = this->end();
    for (UnkBvhEntry** it = begin(); !(result.bits & 2) && it != end; ++it) {
        UnkBvhEntry* entry = *it;
        UnkBvhCollider* other = entry ? entry->collider : nullptr;
        if (!other || !other->enabled)
            continue;
        if (!(other->GetLayers() & mask) || other->IsSame(shape))
            continue;
        if (other->boundsDirty)
            other->UpdateBounds();
        if (!Overlaps(other, bounds))
            continue;
        InitSkip();
        result.bits |= fn_7100d58ab4(shape, const_cast<UnkMtx44*>(xf), reinterpret_cast<ReflectedObject*>(other),
                                     const_cast<Vec2*>(delta), const_cast<UnkBox*>(bounds), mask, arg, flag).bits;
    }
    return result;
}
