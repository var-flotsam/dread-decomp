// Unit 432 (hint CAbilityOpticCamouflage): a nearest-target visitor: keeps the candidate nearest to a point,
// breaking ties by its direction. Result 1 when taken, else the "skip" 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU365.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

static inline UnkVisitResult_b0040 Skip_l3200b8() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__builtin_expect(__cxa_guard_acquire(&g_unk_71726a4780), 0)) {
            g_unk_71726a4778.value = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
    return g_unk_71726a4778;
}

using base::math::CVector3D;

// A 12-word candidate: position in words 1 to 3, direction in words 7 to 9.
struct UnkCandidate_l3200b8 {
    u32 words[12];

    f32 Word(u32 i) const { return *reinterpret_cast<const f32*>(&words[i]); }
    f32 X() const { return Word(1); }
    f32 Y() const { return Word(2); }
    f32 DirX() const { return Word(7); }
    f32 DirY() const { return Word(8); }
    f32 DirZ() const { return Word(9); }

    UnkCandidate_l3200b8& operator=(const UnkCandidate_l3200b8& other) {
        for (u32 i = 0; i < 12; ++i)
            words[i] = other.words[i];
        return *this;
    }
};

struct UnkNearest_l3200b8 {
    u8 pad_0x0[8];
    UnkCandidate_l3200b8 best;  // 0x8
    bool has_best;  // 0x38
    u8 pad_0x39[7];
    CVector3D point;  // 0x40
    u8 pad_0x4c[4];
    const CVector3D* direction;  // 0x50, breaks ties when set
};
static_assert(__builtin_offsetof(UnkNearest_l3200b8, direction) == 0x50, "layout");

static inline f32 Sign_l3200b8(f32 v) { return (f32)((v > 0.0f) - (v < 0.0f)); }

// CLEANUP(steering): __builtin_expect: the two cold branches of the "skip" result's guard, written by hand.
UnkVisitResult_b0040 fn_71003200b8(UnkNearest_l3200b8* self, UnkCandidate_l3200b8* target) {
    bool take = !self->has_best;
    if (!take) {
        f32 bx = self->best.X();
        f32 px = self->point.x;
        f32 by = self->best.Y();
        f32 py = self->point.y;
        f32 oldDy = py - by;
        f32 oldDx = px - bx;
        f32 newDx = px - target->X();
        f32 oldDyy = oldDy * oldDy;
        f32 oldDxx = oldDx * oldDx;
        f32 oldXy = oldDyy + oldDxx;
        f32 zz = self->point.z * self->point.z;
        f32 newDy = py - target->Y();
        f32 newDxx = newDx * newDx;
        f32 newDyy = newDy * newDy;
        f32 oldDist = zz + oldXy;
        f32 newXy = newDyy + newDxx;
        f32 newDist = newXy + zz;
        s32 order = (s32)Sign_l3200b8(oldDist - newDist);
        const CVector3D* dir = self->direction;
        if (dir && order == 0) {
            f32 bestAlong = self->best.DirX() * dir->x + self->best.DirY() * dir->y + self->best.DirZ() * dir->z;
            f32 newAlong = dir->x * target->DirX() + dir->y * target->DirY() + dir->z * target->DirZ();
            order = newAlong > bestAlong;
        }
        take = order >= 1;
    }
    if (take) {
        self->has_best = true;
        self->best = *target;
        return UnkVisitResult_b0040(1);
    }
    return Skip_l3200b8();
}
