// Unit 2177: one step of a search over nodes: takes the first open node not looked at yet, expands it
// (fn_7100c72708), then adds the newest open node to the path unless the path passes there already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNodePoint_lc71edc {
    f32 x;
    f32 y;

    UnkNodePoint_lc71edc() : x(0.0f), y(0.0f) {}
    UnkNodePoint_lc71edc(const UnkNodePoint_lc71edc& o) : x(o.x), y(o.y) {}
    UnkNodePoint_lc71edc& operator=(const UnkNodePoint_lc71edc& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

inline bool IsNear_lc71edc(f32 center, f32 v) {
    return center - 1.0f <= v && center + 1.0f >= v;
}

struct UnkNode_lc71edc {
    UnkNodePoint_lc71edc pos;  // 0x0
    u32 field_0x8;
    f32 layer;  // 0xc
    void* owner;  // 0x10
    u32 field_0x18;
    UnkNodePoint_lc71edc field_0x1c;
    bool visited;  // 0x24
    bool field_0x25;

    UnkNode_lc71edc()
        : field_0x8(0), layer(0.0f), owner(nullptr), field_0x18(0), visited(false), field_0x25(false) {}

    // Whether both nodes are at the same place: close by, on one layer and with one owner.
    bool IsAt(const UnkNode_lc71edc& o) const {
        return IsNear_lc71edc(pos.x, o.pos.x) && IsNear_lc71edc(pos.y, o.pos.y) && layer == o.layer &&
               owner == o.owner;
    }
};
static_assert(sizeof(UnkNode_lc71edc) == 0x28, "UnkNode_lc71edc layout");

// Up to 300 nodes, held in place after their count.
struct UnkNodeList_lc71edc {
    u32 count;
    alignas(4) u8 storage[300 * sizeof(UnkNode_lc71edc)];

    UnkNode_lc71edc* begin() { return reinterpret_cast<UnkNode_lc71edc*>(storage); }
    UnkNode_lc71edc* end() { return begin() + count; }
    UnkNode_lc71edc& Last() { return begin()[count - 1]; }

    UnkNode_lc71edc* Find(const UnkNode_lc71edc& node) {
        UnkNode_lc71edc* it = begin();
        for (; it != end(); ++it) {
            if (it->IsAt(node))
                break;
        }
        return it;
    }
    bool Contains(const UnkNode_lc71edc& node) { return Find(node) != end(); }
    void AddOnce(UnkNode_lc71edc node) {
        if (Contains(node))
            return;
        begin()[count] = node;
        ++count;
    }
    // The first node not looked at yet, now marked; an empty node when there is none.
    UnkNode_lc71edc TakeNext() {
        for (UnkNode_lc71edc& node : *this) {
            if (!node.visited) {
                node.visited = true;
                return node;
            }
        }
        return UnkNode_lc71edc();
    }
};

struct UnkNodeSearch_lc71edc {
    u8 pad_0x0[0x178];
    UnkNodeList_lc71edc open;  // 0x178
    UnkNodeList_lc71edc path;  // 0x305c
};
static_assert(__builtin_offsetof(UnkNodeSearch_lc71edc, path) == 0x305c, "path");

bool fn_7100c72708(UnkNodeSearch_lc71edc* self, UnkNode_lc71edc node);

bool fn_7100c71edc(UnkNodeSearch_lc71edc* self) {
    UnkNode_lc71edc next = self->open.TakeNext();
    bool found = fn_7100c72708(self, next);
    UnkNode_lc71edc& last = self->open.Last();
    if (!self->path.Contains(last))
        self->path.AddOnce(last);
    return found;
}
