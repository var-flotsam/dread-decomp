// Unit 2177: copies the node at an index of one list, then the nodes after it for as long as each lies close to
// the first (within a wider distance when either belongs to the search's target), to the end of another list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

struct UnkNodePoint_lc71c04 {
    f32 x;
    f32 y;

    UnkNodePoint_lc71c04() : x(0.0f), y(0.0f) {}
    UnkNodePoint_lc71c04(const UnkNodePoint_lc71c04& o) : x(o.x), y(o.y) {}
    UnkNodePoint_lc71c04& operator=(const UnkNodePoint_lc71c04& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkNode_lc71c04 {
    UnkNodePoint_lc71c04 pos;  // 0x0
    u32 field_0x8;
    f32 layer;    // 0xc
    void* owner;  // 0x10
    u32 field_0x18;
    UnkNodePoint_lc71c04 field_0x1c;
    bool visited;  // 0x24
    bool field_0x25;

    UnkNode_lc71c04()
        : field_0x8(0), layer(0.0f), owner(nullptr), field_0x18(0), visited(false), field_0x25(false) {}
};
static_assert(sizeof(UnkNode_lc71c04) == 0x28, "UnkNode_lc71c04 layout");

// The nodes follow the count in place; the capacity is not known here.
struct UnkNodeList_lc71c04 {
    u32 count;
    alignas(4) u8 storage[1];

    UnkNode_lc71c04* Data() { return reinterpret_cast<UnkNode_lc71c04*>(storage); }

    // The node at `index`; the list grows to hold it.
    UnkNode_lc71c04& At(u32 index) {
        u32 needed = index + 1;
        if (needed > count) {
            for (u64 i = count; i < needed; ++i)
                new (&Data()[i]) UnkNode_lc71c04();
            count = needed;
        }
        return Data()[index];
    }
    void PushBack(const UnkNode_lc71c04& node) {
        new (&Data()[count]) UnkNode_lc71c04(node);
        ++count;
    }
};

struct UnkNodeSearch_lc71c04 {
    u8 pad_0x0[0x5f40];
    void* target;  // 0x5f40
};

inline bool IsNear_lc71c04(f32 center, f32 v, f32 distance) {
    return center - distance <= v && distance + center >= v;
}

void fn_7100c71c04(UnkNodeSearch_lc71c04* self, UnkNodeList_lc71c04* nodes, u32 index, UnkNodeList_lc71c04* out) {
    UnkNode_lc71c04 first = nodes->At(index);
    out->PushBack(first);
    u32 count = nodes->count;
    for (u32 i = index + 1; i < count; ++i) {
        UnkNode_lc71c04 node = nodes->At(i);
        f32 distance = node.owner == self->target || first.owner == self->target ? 1.0f : 0.1f;
        if (!(IsNear_lc71c04(node.pos.x, first.pos.x, distance) &&
              IsNear_lc71c04(node.pos.y, first.pos.y, distance) && node.layer == first.layer))
            break;
        out->PushBack(node);
    }
}
