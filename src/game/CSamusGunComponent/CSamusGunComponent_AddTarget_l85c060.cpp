// CSamusGunComponent's unit (tools/tu_map.py unit 1315): adds a target to a ten-entry list, one entry per owner: a
// listed owner's entry is replaced when the target lies nearer to the list's point, else skipped. Results: 1 added
// or replaced, 2 full, 3 added and now full, or the guarded "skip".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CAimComponent.h"
#include "game/UnkTU365.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

#include <new>

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

static inline UnkVisitResult_b0040 Skip_l85c060() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4780)) {
            g_unk_71726a4778.value = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
    return g_unk_71726a4778;
}

using base::math::CVector3D;

struct UnkTargetOwner_l85c060 {
    u8 pad_0x0[0x10];
    void* id;  // 0x10
};

// The owner a target belongs to (none when its slot is empty).
static inline void* OwnerId_l85c060(const UnkAimTarget& target) {
    UnkTargetOwner_l85c060* owner = static_cast<UnkTargetOwner_l85c060*>(target.slot.ptr);
    return owner ? owner->id : nullptr;
}

// The record a target's words hold, as far as this function reads it.
struct UnkTargetPlace_l85c060 {
    u32 field_0x0;
    CVector3D position;  // 0x4
};

static inline const UnkTargetPlace_l85c060& PlaceOf_l85c060(const UnkAimTarget& target) {
    return reinterpret_cast<const UnkTargetPlace_l85c060&>(target.words[0]);
}

struct UnkNearestTargets_l85c060 {
    void* vtable;
    base::UnkCountedArray<UnkAimTarget, 10> targets;  // 0x8
    CVector3D point;                                  // 0x2dc
};
static_assert(__builtin_offsetof(UnkNearestTargets_l85c060, point) == 0x2dc, "layout");

static inline f32 Sign_l85c060(f32 v) { return (f32)((v > 0.0f) - (v < 0.0f)); }

UnkVisitResult_b0040 fn_710085c060(UnkNearestTargets_l85c060* self, const UnkAimTarget* target) {
    for (UnkAimTarget& entry : self->targets) {
        if (OwnerId_l85c060(*target) != OwnerId_l85c060(entry))
            continue;
        s32 order = (s32)Sign_l85c060(DistanceSq(self->point, PlaceOf_l85c060(entry).position) -
                                      DistanceSq(self->point, PlaceOf_l85c060(*target).position));
        if (order > 0) {
            entry = *target;
            return UnkVisitResult_b0040(1);
        }
        if (order < 0)
            return Skip_l85c060();
    }

    s32 free = 10 - self->targets.count;
    if (free > 0) {
        new (self->targets.end()) UnkAimTarget(*target);
        ++self->targets.count;
        return UnkVisitResult_b0040(free == 1 ? 3 : 1);
    }
    return UnkVisitResult_b0040(2);
}
