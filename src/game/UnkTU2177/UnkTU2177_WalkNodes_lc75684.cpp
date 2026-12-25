// Unit 2177: walks the open nodes from a given one while they stay on its layer and no nearer hit ends the
// walk, keeping the nodes nearest to and farthest from the search's origin, then adds the farthest (and, off the
// edge, the node where its way meets it) to the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkContact_710012be70 : UnkContactPoint {};

struct UnkNodePoint_lc75684 : CVector2D {
    UnkNodePoint_lc75684() : CVector2D{0.0f, 0.0f} {}
    explicit UnkNodePoint_lc75684(const CVector3D& v) { fn_710007b430(this, &v); }
    UnkNodePoint_lc75684(const UnkNodePoint_lc75684& o) : CVector2D{o.x, o.y} {}
    UnkNodePoint_lc75684& operator=(const UnkNodePoint_lc75684& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

inline bool IsNear_lc75684(f32 center, f32 v, f32 distance) {
    return center - distance <= v && center + distance >= v;
}

struct UnkNode_lc75684 {
    UnkNodePoint_lc75684 pos;  // 0x0
    u32 field_0x8;
    f32 layer;  // 0xc
    void* owner;  // 0x10
    u32 field_0x18;
    UnkNodePoint_lc75684 field_0x1c;
    bool visited;  // 0x24
    bool field_0x25;

    UnkNode_lc75684()
        : field_0x8(0), layer(0.0f), owner(nullptr), field_0x18(0), visited(false), field_0x25(false) {}

    // Whether both nodes are at the same place: close by, on one layer and with one owner.
    bool IsAt(const UnkNode_lc75684& o) const {
        return IsNear_lc75684(pos.x, o.pos.x, 1.0f) && IsNear_lc75684(pos.y, o.pos.y, 1.0f) && layer == o.layer &&
               owner == o.owner;
    }
};
static_assert(sizeof(UnkNode_lc75684) == 0x28, "UnkNode_lc75684 layout");

// Up to 300 nodes, held in place after their count.
struct UnkNodeList_lc75684 {
    u32 count;
    alignas(4) u8 storage[300 * sizeof(UnkNode_lc75684)];

    UnkNode_lc75684* begin() { return reinterpret_cast<UnkNode_lc75684*>(storage); }
    UnkNode_lc75684* end() { return begin() + count; }
    UnkNode_lc75684& Last() { return begin()[count - 1]; }

    UnkNode_lc75684* Find(const UnkNode_lc75684& node) {
        UnkNode_lc75684* it = begin();
        for (; it != end(); ++it) {
            if (it->IsAt(node))
                break;
        }
        return it;
    }
    bool Contains(const UnkNode_lc75684& node) { return Find(node) != end(); }
    void AddOnce(UnkNode_lc75684 node) {
        if (Contains(node))
            return;
        begin()[count] = node;
        ++count;
    }
    // Marks the first node not looked at yet.
    void MarkNext() {
        for (UnkNode_lc75684& node : *this) {
            if (!node.visited) {
                node.visited = true;
                break;
            }
        }
    }
    // The first node not looked at yet; an empty node when there is none.
    UnkNode_lc75684 Next() {
        for (UnkNode_lc75684 node : *this) {
            if (!node.visited)
                return node;
        }
        return UnkNode_lc75684();
    }
};

struct UnkNodeSearch_lc75684 {
    u8 pad_0x0[0x150];
    CVector2D origin;  // 0x150
    u8 pad_0x158[0x20];
    UnkNodeList_lc75684 open;  // 0x178
    UnkNodeList_lc75684 path;  // 0x305c
};
static_assert(__builtin_offsetof(UnkNodeSearch_lc75684, path) == 0x305c, "path");

UnkNode_lc75684 fn_7100c74e4c(UnkNodeSearch_lc75684* self, UnkNodePoint_lc75684 pos, void* owner, bool flag,
                              bool* found);

inline bool Differs_lc75684(const f32& a, const f32& b) {
    return a - g_unk_7101647774 > b || a + g_unk_7101647774 < b;
}

inline f32 Square_lc75684(f32 v) {
    return v * v;
}

inline f32 DistSq_lc75684(const CVector2D& a, const CVector2D& b) {
    return Square_lc75684(a.x - b.x) + Square_lc75684(a.y - b.y);
}

void fn_7100c75684(UnkNodeSearch_lc75684* self, UnkNode_lc75684* nearest, UnkNode_lc75684* node,
                   const UnkSegment2D* edge, const CVector2D* goal, f32 limit, f32 distance) {
    f32 layer = node->layer;
    UnkNode_lc75684 farthest = *node;
    UnkContact_710012be70 contact = {};
    UnkSegment2D way(self->origin, node->pos);
    bool hit = fn_710012be70(&way, edge, &contact, false, 1.0f);
    f32 current = distance;
    while (limit >= current) {
        if (!IsNear_lc75684(node->layer, layer, 0.001f))
            break;
        if (hit)
            limit = DistSq_lc75684(UnkNodePoint_lc75684(contact.point), self->origin);
        else
            limit = DistSq_lc75684(*goal, self->origin);
        current = DistSq_lc75684(node->pos, self->origin);
        if (current < distance)
            *nearest = *node;
        else if (current > distance)
            farthest = *node;
        self->open.MarkNext();
        *node = self->open.Next();
        {
            UnkSegment2D next(self->origin, node->pos);
            fn_7100125b44(&way, &next);
        }
        hit = fn_710012be70(&way, edge, &contact, false, 1.0f);
        current = DistSq_lc75684(node->pos, self->origin);
    }

    if (!fn_7100125c64(edge, &farthest.pos, true, 0.001f)) {
        bool found = false;
        UnkNode_lc75684 crossing = fn_7100c74e4c(self, farthest.pos, farthest.owner, true, &found);
        if (crossing.field_0x25) {
            if (!self->path.Contains(crossing))
                self->path.AddOnce(crossing);
        }
    }
    if (Differs_lc75684(nearest->pos.x, farthest.pos.x) || Differs_lc75684(nearest->pos.y, farthest.pos.y)) {
        if (!self->path.Contains(farthest))
            self->path.AddOnce(farthest);
    }
}
