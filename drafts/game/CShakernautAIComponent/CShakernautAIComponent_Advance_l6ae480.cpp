// CShakernautAIComponent unit: moves one of the two tracked points a step along the owner's facing, checks
// the new point, and records an impact for it in the slot its count names. Names and layouts are placeholders.

#include "types.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkVector_71006b2318;
void fn_71006b2318(UnkVector_71006b2318* self, u32 capacity);

struct UnkShkImpact_ovb0041;
struct UnkShkPoint_ovb0041;
struct UnkShkTarget_ovb0041;
void fn_71006b14ec(UnkShkImpact_ovb0041* self, const UnkShkPoint_ovb0041* at, void* unused, UnkShkTarget_ovb0041* target);

struct UnkShkAdvanceOwner {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
};

struct UnkShkImpactSlot {
    CVector3D field_0x0;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    void* field_0x18;

    UnkShkImpactSlot()
        : field_0x0{-1.0f, 0.0f, 0.0f}, field_0xc(0), field_0x10(0), field_0x14(0), field_0x18(nullptr) {}
    void* operator new(decltype(sizeof(0)), void* where) { return where; }
};
static_assert(sizeof(UnkShkImpactSlot) == 0x20, "UnkShkImpactSlot layout");

struct UnkShkImpactList {
    UnkShkImpactSlot* data;  // 0x0
    u32 size;                // 0x8
    u32 capacity;            // 0xc
    u32 growStep;            // 0x10
    bool growable;           // 0x14
    u8 pad_0x15[0x13];

    void Reserve(u32 n) { fn_71006b2318(reinterpret_cast<UnkVector_71006b2318*>(this), n); }

    // The slot at `index`, growing the list to reach it when it may grow.
    UnkShkImpactSlot& At(u32 index) {
        if (growable && size <= index) {
            u32 n = capacity;
            if (n <= index && growStep != 0)
                n = (index / growStep + 1) * growStep;
            Reserve(n);
            u32 newSize = index + 1;
            Reserve(newSize);
            for (u32 i = size; i < newSize; i++)
                new (&data[i]) UnkShkImpactSlot();
            size = newSize;
        }
        return data[index];
    }
};
static_assert(sizeof(UnkShkImpactList) == 0x28, "UnkShkImpactList layout");

struct UnkShkTracks {
    UnkShkImpactList listA;  // 0x0
    UnkShkImpactList listB;  // 0x28
    u8 pad_0x50[0x4];
    u32 countA;              // 0x54
    u32 countB;              // 0x58
    u8 pad_0x5c[0x8];
    CVector2D pointA;        // 0x64
    CVector2D pointB;        // 0x6c
};

struct UnkShkAdvanceAI {
    u8 pad_0x0[0x30];
    UnkShkAdvanceOwner* owner;  // 0x30
    u8 pad_0x38[0x14818 - 0x38];
    UnkShkTracks tracks;  // 0x14818
};
static_assert(__builtin_offsetof(UnkShkAdvanceAI, tracks) == 0x14818, "UnkShkAdvanceAI layout");

bool fn_71006b17d0(UnkShkAdvanceAI* self, bool facingRight, CVector2D* point, f32* radius);

static inline CVector2D FacingOf(UnkShkAdvanceOwner* owner) {
    const base::math::Matrix44& m = fn_710002614c(&owner->xform);
    CVector3D axis = {m.m[2], m.m[6], m.m[10]};
    CVector2D flat;
    fn_710007b430(&flat, &axis);
    return flat;
}

static inline f32 AlongX(const CVector2D& v) {
    return v.x * 1.0f + v.y * 0.0f;
}

bool fn_71006ae480(UnkShkAdvanceAI* self, bool first) {
    UnkShkTracks& tracks = self->tracks;
    UnkShkImpactSlot* slot;
    CVector2D* point;
    bool hit;
    if (first) {
        f32 speed = tracks.countA == 0 ? 150.0f : 100.0f;
        f32 side = AlongX(FacingOf(self->owner));
        CVector2D step = {speed * 1.0f, speed * 0.0f};
        f32 x, y;
        if (side > 0.0f) {
            tracks.pointA.x = x = step.x + tracks.pointA.x;
            tracks.pointA.y = y = step.y + tracks.pointA.y;
        } else {
            tracks.pointA.x = x = tracks.pointA.x - step.x;
            tracks.pointA.y = y = tracks.pointA.y - step.y;
        }
        point = &tracks.pointA;
        f32 radius = 50.0f;
        bool facingRight = AlongX(FacingOf(self->owner)) > 0.0f;
        CVector2D at = {x, y};
        hit = fn_71006b17d0(self, facingRight, &at, &radius);
        slot = &tracks.listA.At(tracks.countA);
    } else {
        f32 speed = tracks.countB == 0 ? 150.0f : 100.0f;
        f32 side = AlongX(FacingOf(self->owner));
        CVector2D step = {speed * 1.0f, speed * 0.0f};
        f32 x, y;
        if (side > 0.0f) {
            tracks.pointB.x = x = step.x + tracks.pointB.x;
            tracks.pointB.y = y = step.y + tracks.pointB.y;
        } else {
            tracks.pointB.x = x = tracks.pointB.x - step.x;
            tracks.pointB.y = y = tracks.pointB.y - step.y;
        }
        point = &tracks.pointB;
        f32 radius = 50.0f;
        bool facingRight = AlongX(FacingOf(self->owner)) > 0.0f;
        CVector2D at = {x, y};
        hit = fn_71006b17d0(self, facingRight, &at, &radius);
        slot = &tracks.listB.At(tracks.countB);
    }
    fn_71006b14ec(reinterpret_cast<UnkShkImpact_ovb0041*>(slot), reinterpret_cast<const UnkShkPoint_ovb0041*>(point),
                  nullptr, reinterpret_cast<UnkShkTarget_ovb0041*>(self->owner));
    return hit;
}
