#pragma once

// UnkTU2177: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2177,
// 0x7100c66ab0-0x7100c77e78). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/malloc.h"
#include "types.h"

struct UnkElem188;
struct UnkTUHeader;

void fn_7100c66ab0(void* vector);
extern UnkTUHeader g_unk_7172791e70 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172791e88 __attribute__((visibility("hidden")));
extern base::global::CRntVector<UnkElem188> g_unk_7172791e48;

// The search along the outlines that a cone meets, with its nodes and lists of nodes.
struct UnkNodePoint_lc75684 : base::math::CVector2D {
    UnkNodePoint_lc75684() : base::math::CVector2D{0.0f, 0.0f} {}
    explicit UnkNodePoint_lc75684(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
    UnkNodePoint_lc75684(const UnkNodePoint_lc75684& o) : UnkNodePoint_lc75684() { *this = o; }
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

struct UnkTree;

struct UnkNodeSearch_lc75684 {
    u8 pad_0x0[0x150];
    base::math::CVector2D origin;     // 0x150
    base::math::CVector2D direction;  // 0x158
    u8 pad_0x160[0x8];
    u32 mask;                  // 0x168
    f32 reach;                 // 0x16c
    UnkTree* tree;             // 0x170
    UnkNodeList_lc75684 open;  // 0x178
    UnkNodeList_lc75684 path;  // 0x305c
    void* target;              // 0x5f40
};
static_assert(__builtin_offsetof(UnkNodeSearch_lc75684, path) == 0x305c, "path");
static_assert(__builtin_offsetof(UnkNodeSearch_lc75684, target) == 0x5f40, "target");

// A 2D vector whose copies are not trivial.
struct UnkVec2_lc6e8c4 {
    UnkVec2_lc6e8c4() {}
    UnkVec2_lc6e8c4(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_lc6e8c4(const UnkVec2_lc6e8c4& o) : x(o.x), y(o.y) {}
    UnkVec2_lc6e8c4& operator=(const UnkVec2_lc6e8c4& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    f32 x;
    f32 y;
};

struct UnkOutline_lc72708;
struct UnkScan_lc72708;

struct UnkVec2_lc72708 {
    UnkVec2_lc72708() {}
    UnkVec2_lc72708(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_lc72708(const UnkVec2_lc72708& o) : x(o.x), y(o.y) {}
    UnkVec2_lc72708& operator=(const UnkVec2_lc72708& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    f32 x;
    f32 y;
};

struct UnkPlace_lc72708 {
    UnkPlace_lc72708() : pos(0.0f, 0.0f), side(0), angle(0.0f), outline(nullptr), edge(0) {}
    UnkPlace_lc72708(const UnkVec2_lc72708& p, u32 s, f32 a, const UnkOutline_lc72708* o, u32 e)
        : pos(p), side(s), angle(a), outline(o), edge(e) {}
    bool HasNextEdge() const;  // in UnkTU2177_JoinEvents_lc72708.cpp

    UnkVec2_lc72708 pos;
    u32 side;
    f32 angle;
    const UnkOutline_lc72708* outline;  // 0x10
    u32 edge;                           // 0x18
};

struct UnkRecord_lc72708 : UnkPlace_lc72708 {
    UnkRecord_lc72708() : field_0x1c(0.0f, 0.0f), used(false), valid(false) {}
    UnkRecord_lc72708(const UnkVec2_lc72708& p, u32 s, f32 a, const UnkOutline_lc72708* o, u32 e, u8 is_used = 0,
                      u8 is_valid = 1)
        : UnkPlace_lc72708(p, s, a, o, e), field_0x1c(0.0f, 0.0f), used(is_used), valid(is_valid) {}

    // Goes to a place on the outline it is on.
    void MoveTo(const UnkVec2_lc72708& p, u32 s, f32 a, u32 e) {
        pos = p;
        side = s;
        angle = a;
        edge = e;
        field_0x1c = UnkVec2_lc72708(0.0f, 0.0f);
    }

    UnkVec2_lc72708 field_0x1c;
    u8 used;  // 0x24
    u8 valid;
};
static_assert(sizeof(UnkRecord_lc72708) == 0x28, "UnkRecord_lc72708 layout");

// The record is an UnkNode_lc75684, by value.
bool fn_7100c72708(UnkScan_lc72708* self, UnkRecord_lc72708 cursor);
UnkNode_lc75684 fn_7100c74e4c(UnkNodeSearch_lc75684* self, UnkNodePoint_lc75684 pos, void* owner, bool flag,
                              bool* found);
void fn_7100c75684(UnkNodeSearch_lc75684* self, UnkNode_lc75684* nearest, UnkNode_lc75684* node,
                   const UnkSegment2D* edge, const base::math::CVector2D* goal, f32 limit, f32 distance);
