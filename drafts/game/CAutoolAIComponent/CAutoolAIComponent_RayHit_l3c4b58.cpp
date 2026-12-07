// CAutoolAIComponent: casts a ray from the smart object's use position along its up axis and returns
// the nearest point where it crosses an edge of the group's path (closing the loop in mode 3).
// Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkContact2D.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

struct UnkUnit443Vec3 {
    f32 x;
    f32 y;
    f32 z;
    UnkUnit443Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkUnit443Vec3(const UnkUnit443Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    UnkUnit443Vec3 operator*(f32 s) const { return UnkUnit443Vec3(x * s, y * s, z * s); }
    UnkUnit443Vec3 operator+(const UnkUnit443Vec3& o) const { return UnkUnit443Vec3(x + o.x, y + o.y, z + o.z); }
};

struct UnkUnit443Self;
struct UnkContact_710012be70;

UnkUnit443Vec3 CAISmartObjectComponent_GetUseOffsetPosition(const UnkUnit443Self* self);
bool fn_710012be70(const UnkSegment2D* a, const UnkSegment2D* b, UnkContact_710012be70* out, bool collinear,
                   f32 tolerance);

// A point of the path: polymorphic, 0x20 bytes, destroyed in place.
struct UnkPathPoint_l3c4b58 {
    virtual void vf_0x0();
    virtual ~UnkPathPoint_l3c4b58();
    virtual const base::math::CVector3D* GetPosition() const;
    u8 pad_0x8[0x18];
};
static_assert(sizeof(UnkPathPoint_l3c4b58) == 0x20, "");

// The path's point array (a base::global::CRntVector, copied by fn_71003c00b0).
struct UnkPointList_l3c4b58 {
    UnkPathPoint_l3c4b58* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;
};

// The path (the same layout as UnkItem: a vtable, the points, a flag and cleared state).
struct UnkPath_l3c4b58 {
    void** vtable;
    UnkPointList_l3c4b58 points;
    u8 field_0x30;
    u8 pad_0x31[3];
    u64_a4 field_0x34;
    u64_a4 field_0x3c;
    u64_a4 field_0x44;

    UnkPath_l3c4b58(const UnkPath_l3c4b58& other) {
        vtable = g_unk_7101cac938 + 2;
        fn_71003c00b0(reinterpret_cast<UnkSub*>(&points), reinterpret_cast<const UnkSub*>(&other.points));
        field_0x30 = other.field_0x30;
        field_0x34 = 0;
        field_0x3c = 0;
        field_0x44 = 0;
    }
    ~UnkPath_l3c4b58() {
        vtable = g_unk_7101cac938 + 2;
        if (points.data) {
            for (u32 i = 0; i < points.count; ++i)
                points.data[i].~UnkPathPoint_l3c4b58();
            points.count = 0;
            points.allocator->Free(points.data);
            points.capacity = 0;
        }
    }
};

struct UnkPathOwner_l3c4b58 {
    u8 pad_0x0[0x40];
    UnkPath_l3c4b58* path;
};

struct UnkPathRef_l3c4b58 {
    u8 pad_0x0[0x10];
    UnkPathOwner_l3c4b58* owner;
};

struct UnkAutoolAI_l3c4b58 {
    u8 pad_0x0[0x13b8];
    s32 path_mode;
    u8 pad_0x13bc[0x14700 - 0x13bc];
    UnkPathRef_l3c4b58* path_ref;
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c4b58, path_ref) == 0x14700, "");

struct UnkActor_l3c4b58 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
};

struct UnkSmartObject_l3c4b58 {
    u8 pad_0x0[0x18];
    UnkActor_l3c4b58* actor;
};

// The 2D segment between two points, projected.
static inline UnkSegment2D FlatSegment(const UnkUnit443Vec3& a, const UnkUnit443Vec3& b) {
    base::math::CVector2D start;
    fn_710007b430(&start, reinterpret_cast<const base::math::CVector3D*>(&a));
    base::math::CVector2D end;
    fn_710007b430(&end, reinterpret_cast<const base::math::CVector3D*>(&b));
    return UnkSegment2D(start, end);
}

static inline UnkSegment2D FlatSegment(const UnkPathPoint_l3c4b58& a, const UnkPathPoint_l3c4b58& b) {
    base::math::CVector2D start;
    fn_710007b430(&start, a.GetPosition());
    base::math::CVector2D end;
    fn_710007b430(&end, b.GetPosition());
    return UnkSegment2D(start, end);
}

base::math::Vector3 fn_71003c4b58(UnkAutoolAI_l3c4b58* self, UnkSmartObject_l3c4b58* smart_object) {
    UnkUnit443Vec3 pos =
        CAISmartObjectComponent_GetUseOffsetPosition(reinterpret_cast<const UnkUnit443Self*>(smart_object));
    const base::math::Matrix44& m = fn_710002614c(&smart_object->actor->transform);
    UnkUnit443Vec3 up(m.m[1], m.m[5], m.m[9]);
    base::math::Vector3 result(0.0f, 0.0f, 0.0f);

    UnkPathRef_l3c4b58* ref = self->path_ref;
    if (!ref || !ref->owner)
        return result;
    UnkPath_l3c4b58 path(*ref->owner->path);
    f32 best = 100000.0f;
    for (u32 i = 0; i < path.points.count; ++i) {
        u32 from = i;
        u32 to = i + 1;
        if (to == path.points.count) {
            // The last edge closes the loop back to the first point in mode 3.
            const bool closed = self->path_mode == 3;
            from = closed ? 0 : i;
            to = path.points.count - closed;
        }
        if (to >= path.points.count)
            continue;

        UnkSegment2D ray = FlatSegment(pos, up * best + pos);
        UnkSegment2D edge = FlatSegment(path.points.data[from], path.points.data[to]);
        UnkContact2D contact = {};
        if (!fn_710012be70(&ray, &edge, reinterpret_cast<UnkContact_710012be70*>(&contact), false, 0.0f))
            continue;
        f32 dx = pos.x - contact.point.x;
        f32 dy = pos.y - contact.point.y;
        f32 dz = pos.z - contact.point.z;
        f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist < best) {
            best = dist;
            result = reinterpret_cast<const base::math::Vector3&>(contact.point);
        }
    }
    return result;
}
