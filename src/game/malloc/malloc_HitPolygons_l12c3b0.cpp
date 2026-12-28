// malloc unit (tools/tu_map.py unit 110): a segment against every edge of a set of 2D polygons, adding
// each contact to a list of at most 16.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector3D;

// The number of points that start an edge; an open polygon has none after its last point.
static inline u32 PointCount(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The polygons to test and their count.
struct UnkPathSet2D {
    const UnkPolygon2D* polygons;
    u32 count;
};

// A contact as fn_710012be70 fills it; copied member by member.
struct UnkPathContact {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;

    UnkPathContact& operator=(const UnkPathContact& o) {
        point.x = o.point.x;
        point.y = o.point.y;
        point.z = o.point.z;
        normal_a.x = o.normal_a.x;
        normal_a.y = o.normal_a.y;
        normal_a.z = o.normal_a.z;
        normal_b.x = o.normal_b.x;
        normal_b.y = o.normal_b.y;
        normal_b.z = o.normal_b.z;
        field_0x24 = o.field_0x24;
        flags = o.flags;
        return *this;
    }
};
static_assert(sizeof(UnkPathContact) == 0x2c, "UnkPathContact layout");

// The list this test fills: a count and raw storage for 16 contacts.
struct UnkContactList16 {
    u32 count;
    alignas(4) u8 storage[16 * sizeof(UnkPathContact)];

    UnkPathContact* Data() { return reinterpret_cast<UnkPathContact*>(storage); }

    void Add(const UnkPathContact& c) {
        u32 n = count;
        if (n < 16) {
            Data()[n] = c;
            count = n + 1;
        }
    }
};

bool fn_710012c3b0(const UnkSegment2D* seg, const UnkPathSet2D* paths, UnkContactList2D* list, bool) {
    UnkContactList16* contacts = reinterpret_cast<UnkContactList16*>(list);
    bool hit = false;
    for (u32 i = 0, count = paths->count; i < count; ++i) {
        const UnkPolygon2D& polygon = paths->polygons[i];
        u32 points = PointCount(polygon);
        u32 edges = points - ((points < 3) | (polygon.closed ^ 1));
        for (u32 j = 0; j < edges; ++j) {
            UnkPathContact contact = {};
            UnkSegment2D edge(polygon.vertices[j].pos, polygon.vertices[(j + 1) % points].pos);
            bool edge_hit = fn_710012be70(seg, &edge, reinterpret_cast<UnkContact_710012be70*>(&contact), false,
                                          0.0f);
            hit |= edge_hit;
            if (edge_hit)
                contacts->Add(contact);
        }
    }
    return hit;
}
