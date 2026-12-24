// CShakernautAIComponent unit: moves one of the two tracked points a step along the x axis, towards where the
// owner faces, checks the new point and records an impact for it.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkVector_71006b2318;
void fn_71006b2318(UnkVector_71006b2318* self, u32 capacity);

struct UnkShkImpact_ovb0041;
struct UnkShkPoint_ovb0041;
struct UnkShkTarget_ovb0041;
void fn_71006b14ec(UnkShkImpact_ovb0041* self, const UnkShkPoint_ovb0041* at, void* unused, UnkShkTarget_ovb0041* target);

struct UnkShkOwner_l6ae480 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
};

struct UnkShkImpactSlot_l6ae480 {
    CVector3D field_0x0;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    void* field_0x18;

    UnkShkImpactSlot_l6ae480()
        : field_0x0{-1.0f, 0.0f, 0.0f}, field_0xc(0), field_0x10(0), field_0x14(0), field_0x18(nullptr) {}
    void* operator new(decltype(sizeof(0)), void* where) { return where; }
};
static_assert(sizeof(UnkShkImpactSlot_l6ae480) == 0x20, "UnkShkImpactSlot_l6ae480 layout");

struct UnkShkImpactList_l6ae480 {
    UnkShkImpactSlot_l6ae480* data;  // 0x0
    u32 size;                        // 0x8
    u32 capacity;                    // 0xc
    u32 growStep;                    // 0x10
    bool growable;                   // 0x14
    u8 pad_0x15[0x13];

    void Reserve(u32 n) { fn_71006b2318(reinterpret_cast<UnkVector_71006b2318*>(this), n); }

    // The slot at `index`, growing the list to reach it when it may grow.
    UnkShkImpactSlot_l6ae480& At(u32 index) {
        if (growable && size <= index) {
            u32 n = capacity;
            if (n <= index && growStep != 0)
                n = (index / growStep + 1) * growStep;
            Reserve(n);
            u32 newSize = index + 1;
            Reserve(newSize);
            for (u32 i = size; i < newSize; i++)
                new (&data[i]) UnkShkImpactSlot_l6ae480();
            size = newSize;
        }
        return data[index];
    }
};
static_assert(sizeof(UnkShkImpactList_l6ae480) == 0x28, "UnkShkImpactList_l6ae480 layout");

struct UnkShkTracks_l6ae480 {
    UnkShkImpactList_l6ae480 listA;  // 0x0
    UnkShkImpactList_l6ae480 listB;  // 0x28
    u8 pad_0x50[0x4];
    u32 countA;       // 0x54
    u32 countB;       // 0x58
    u8 pad_0x5c[0x8];
    CVector2D pointA;  // 0x64
    CVector2D pointB;  // 0x6c
};

struct UnkShkAI_l6ae480 {
    u8 pad_0x0[0x30];
    UnkShkOwner_l6ae480* owner;  // 0x30
    u8 pad_0x38[0x14818 - 0x38];
    UnkShkTracks_l6ae480 tracks;  // 0x14818
};
static_assert(__builtin_offsetof(UnkShkAI_l6ae480, tracks) == 0x14818, "UnkShkAI_l6ae480 layout");

bool fn_71006b17d0(UnkShkAI_l6ae480* self, bool forward, const CVector2D* from, f32* distance);

static inline CVector3D ColumnZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// Whether the owner's z axis points along `axis`.
static inline bool Faces(const UnkShkOwner_l6ae480* owner, const CVector2D& axis) {
    CVector2D flat;
    CVector3D z = ColumnZ(fn_710002614c(&owner->xform));
    fn_710007b430(&flat, &z);
    return flat.x * axis.x + flat.y * axis.y > 0.0f;
}

bool fn_71006ae480(UnkShkAI_l6ae480* self, bool first) {
    const CVector2D right = {1.0f, 0.0f};
    UnkShkTracks_l6ae480& tracks = self->tracks;
    UnkShkImpactSlot_l6ae480* slot;
    CVector2D* point;
    bool hit;
    if (first) {
        f32 speed = tracks.countA == 0 ? 150.0f : 100.0f;
        f32 x, y;
        bool towards = Faces(self->owner, right);
        f32 stepY = right.y * speed;
        if (towards) {
            tracks.pointA.x = x = right.x * speed + tracks.pointA.x;
            tracks.pointA.y = y = stepY + tracks.pointA.y;
        } else {
            tracks.pointA.x = x = tracks.pointA.x - right.x * speed;
            tracks.pointA.y = y = tracks.pointA.y - stepY;
        }
        point = &tracks.pointA;
        f32 distance = 50.0f;
        bool forward = Faces(self->owner, right);
        CVector2D at = {x, y};
        hit = fn_71006b17d0(self, forward, &at, &distance);
        slot = &tracks.listA.At(tracks.countA);
    } else {
        f32 speed = tracks.countB == 0 ? 150.0f : 100.0f;
        f32 x, y;
        bool towards = Faces(self->owner, right);
        f32 stepY = right.y * speed;
        if (towards) {
            tracks.pointB.x = x = right.x * speed + tracks.pointB.x;
            tracks.pointB.y = y = stepY + tracks.pointB.y;
        } else {
            tracks.pointB.x = x = tracks.pointB.x - right.x * speed;
            tracks.pointB.y = y = tracks.pointB.y - stepY;
        }
        point = &tracks.pointB;
        f32 distance = 50.0f;
        bool forward = Faces(self->owner, right);
        CVector2D at = {x, y};
        hit = fn_71006b17d0(self, forward, &at, &distance);
        slot = &tracks.listB.At(tracks.countB);
    }
    fn_71006b14ec(reinterpret_cast<UnkShkImpact_ovb0041*>(slot), reinterpret_cast<const UnkShkPoint_ovb0041*>(point),
                  nullptr, reinterpret_cast<UnkShkTarget_ovb0041*>(self->owner));
    return hit;
}
