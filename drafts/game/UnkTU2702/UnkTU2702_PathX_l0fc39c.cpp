// Unit 2702 (hint CAIComponent): an AI component's x of the path's last segment's end when its
// transform's m[2] is positive, else of its first point. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkPathOwner_l0fc39c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkPathPoint_l0fc39c {
    f32 x, y, z;
};

struct UnkPathSelf_l0fc39c {
    u8 pad_0x0[0x30];
    UnkPathOwner_l0fc39c* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPathPoint_l0fc39c* points;  // 0x68
    u32 count;                 // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94

    // The path's points other than a closing one.
    u32 Open() const {
        bool open = closed == 0;
        return (count != 0) & open;
    }
};

inline const base::math::CVector2D& Pt_l0fc39c(const UnkPathPoint_l0fc39c* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

// The bits of x of the path's first point.
inline u32 FirstX_l0fc39c(const UnkPathSelf_l0fc39c* self) {
    UnkPathPoint_l0fc39c* points = self->points;
    UnkSegment2D seg(Pt_l0fc39c(points), Pt_l0fc39c(self->count == 1 ? points : points + 1));
    return *reinterpret_cast<const u32*>(&seg.start.x);
}

// The bits of x of the end of the path's last segment, 0 when there is none.
inline u32 LastX_l0fc39c(const UnkPathSelf_l0fc39c* self) {
    u32 n = self->count - self->Open();
    if (n == 0)
        return 0;
    u32 last = n - 1;
    UnkPathPoint_l0fc39c* points = self->points;
    UnkSegment2D seg(Pt_l0fc39c(&points[last]), Pt_l0fc39c(self->Open() ? &points[n] : &points[0]));
    return *reinterpret_cast<const u32*>(&seg.end.x);
}

bool fn_71010fc39c(void* ai, u32* out) {
    UnkPathSelf_l0fc39c* self = reinterpret_cast<UnkPathSelf_l0fc39c*>(ai);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    u32 x;
    if (m.m[2] > 0) {
        u32 n = self->count - self->Open();
        if (n == 0)
            return false;
        x = LastX_l0fc39c(self);
    } else {
        if (self->count == self->Open())
            return false;
        x = FirstX_l0fc39c(self);
    }
    *out = x;
    return true;
}
