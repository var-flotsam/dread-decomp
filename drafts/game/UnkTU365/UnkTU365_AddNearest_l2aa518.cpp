// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): adds an entry to a list with room for 128, kept
// nearest first to a point, and says whether it fitted, was the last to fit or found the list full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPosition_l2aa518 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkEntry_l2aa518 {
    u32 field_0x0;
    UnkPosition_l2aa518 pos;  // 0x4
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;

    UnkEntry_l2aa518(const UnkEntry_l2aa518& o) { Copy(o); }
    UnkEntry_l2aa518& operator=(const UnkEntry_l2aa518& o) {
        Copy(o);
        return *this;
    }

private:
    void Copy(const UnkEntry_l2aa518& o) {
        field_0x0 = o.field_0x0;
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
        field_0x10 = o.field_0x10;
        field_0x14 = o.field_0x14;
        field_0x18 = o.field_0x18;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        field_0x24 = o.field_0x24;
        field_0x28 = o.field_0x28;
        field_0x2c = o.field_0x2c;
    }
};
static_assert(sizeof(UnkEntry_l2aa518) == 0x30, "UnkEntry_l2aa518 layout");

static inline f32 Sign_l2aa518(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

struct UnkPoint_l2aa518 {
    f32 x;
    f32 y;
    f32 z;
    UnkPoint_l2aa518(const UnkPoint_l2aa518& o) : x(o.x), y(o.y), z(o.z) {}
};

// Nearest first to `center`, in the plane.
struct UnkNearer_l2aa518 {
    UnkPoint_l2aa518 center;

    explicit UnkNearer_l2aa518(const UnkPoint_l2aa518& center) : center(center) {}

    f32 DistanceSq(const CVector3D& p) const {
        return (center.x - p.x) * (center.x - p.x) + (center.y - p.y) * (center.y - p.y) +
               (center.z - p.z) * (center.z - p.z);
    }
    bool operator()(const UnkEntry_l2aa518& a, const UnkEntry_l2aa518& b) const {
        f32 distance_b = DistanceSq({b.pos.x, b.pos.y, 0.0f});
        f32 distance_a = DistanceSq({a.pos.x, a.pos.y, 0.0f});
        return (s32)Sign_l2aa518(distance_b - distance_a) > 0;
    }
};

// 1 added, 2 full, 3 added as the last that fits.
struct UnkPushResult_l2aa518 {
    u32 code;
    UnkPushResult_l2aa518() {}
    UnkPushResult_l2aa518(const UnkPushResult_l2aa518& o) : code(o.code) {}
};

// std::__sort over the entries (src/game_s7/fn_71002aa690.cpp defines it with no parameters).
extern "C" void fn_71002aa690();

static inline void Sort_l2aa518(UnkEntry_l2aa518* first, UnkEntry_l2aa518* last, UnkNearer_l2aa518& nearer) {
    using SortFunction = void (*)(UnkEntry_l2aa518*, UnkEntry_l2aa518*, UnkNearer_l2aa518&);
    reinterpret_cast<SortFunction>(fn_71002aa690)(first, last, nearer);
}

// A list with room for a fixed number of entries after its count.
struct UnkEntryList_l2aa518 {
    u32 count;  // 0x0
    u8 storage[128 * 0x30];  // 0x4

    UnkEntry_l2aa518* items() { return reinterpret_cast<UnkEntry_l2aa518*>(&count + 1); }

    UnkEntry_l2aa518* begin() { return items(); }
    UnkEntry_l2aa518* end() { return items() + count; }
    void Push(const UnkEntry_l2aa518& entry) {
        new (&items()[count]) UnkEntry_l2aa518(entry);
        ++count;
    }
};

struct UnkNearestList_l2aa518 {
    u8 pad_0x0[8];
    UnkEntryList_l2aa518 list;     // 0x8
    UnkPoint_l2aa518 center;  // 0x180c
};
static_assert(__builtin_offsetof(UnkNearestList_l2aa518, center) == 0x180c, "UnkNearestList_l2aa518 layout");

UnkPushResult_l2aa518 fn_71002aa518(UnkNearestList_l2aa518* self, const UnkEntry_l2aa518* entry) {
    UnkPushResult_l2aa518 result;
    s32 room = 128 - self->list.count;
    if (room > 0) {
        self->list.Push(*entry);
        result.code = room == 1 ? 3 : 1;
    } else {
        result.code = 2;
        UnkEntry_l2aa518& last = self->list.items()[self->list.count - 1];
        if (UnkNearer_l2aa518(self->center)(*entry, last))
            self->list.items()[self->list.count - 1] = last;
    }
    UnkNearer_l2aa518 nearer(self->center);
    Sort_l2aa518(self->list.begin(), self->list.end(), nearer);
    return result;
}
