// Unit 356: pulls a path taut through a list of portals (the funnel algorithm) and marks the portals whose
// point the path turns at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkTU376.h"
#include "types.h"

// A 2D point, copied component by component.
struct UnkPoint_l285a58 {
    f32 x, y;

    UnkPoint_l285a58() : x(0.0f), y(0.0f) {}
    UnkPoint_l285a58(const UnkPoint_l285a58& other) : x(other.x), y(other.y) {}
    UnkPoint_l285a58& operator=(const UnkPoint_l285a58& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// The portal's payload, built by its out-of-line constructor.
struct UnkPortalData_l285a58 {
    u32 data[0x40];

    UnkPortalData_l285a58() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
};

// One portal: its two ends, and the point the path takes through it.
struct UnkPortal_l285a58 {
    u32 type;  // 2: a single point the path must pass
    u16 field_0x4;
    u8 field_0x6;
    UnkPoint_l285a58 left;       // 0x8
    UnkPoint_l285a58 right;      // 0x10
    UnkPortalData_l285a58 data;  // 0x18
    UnkPoint_l285a58 point;      // 0x118
    bool on_path;                // 0x120
    u8 pad_0x121[0x7];

    UnkPortal_l285a58() : type(0), field_0x4(0xffff), field_0x6(0xff), on_path(false) {}
};
static_assert(sizeof(UnkPortal_l285a58) == 0x128, "UnkPortal_l285a58 layout");

// A list of portals with its count in front.
struct UnkPortalList_l285a58 {
    u32 count;
    // Storage for the portals; only the first `count` are constructed.
    u8 storage[sizeof(UnkPortal_l285a58)];

    UnkPortal_l285a58* Data() { return reinterpret_cast<UnkPortal_l285a58*>(storage); }
    UnkPortal_l285a58& Back() { return Data()[count - 1]; }

    // The portal at `index`, growing the list to cover it first.
    UnkPortal_l285a58& At(u32 index) {
        u32 size = index + 1;
        if (size > count) {
            for (u32 i = count; i < size; ++i)
                new (&Data()[i]) UnkPortal_l285a58();
            count = size;
        }
        return Data()[index];
    }
};

// Twice the signed area of the triangle (a, b, c).
static inline f32 TriArea(const UnkPoint_l285a58& a, const UnkPoint_l285a58& b, const UnkPoint_l285a58& c) {
    f32 abx = b.x - a.x;
    f32 aby = b.y - a.y;
    f32 acx = c.x - a.x;
    f32 acy = c.y - a.y;
    return aby * acx - abx * acy;
}

static inline bool Near(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }

static inline bool Same(const UnkPoint_l285a58& a, const UnkPoint_l285a58& b) {
    return Near(a.x, b.x) && Near(a.y, b.y);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100285a58(void* self, UnkPortalList_l285a58* list) {
    UnkPortal_l285a58& first = list->At(0);
    first.on_path = true;
    UnkPoint_l285a58 apex = first.left;
    UnkPoint_l285a58 left = first.left;
    UnkPoint_l285a58 right = first.right;
    first.point = apex;
    u32 left_index = 0;
    u32 right_index = 0;
    for (u32 i = 1; i < list->count; ++i) {
        u32 type = list->At(i).type;
        const UnkPoint_l285a58& next_left = list->At(i).left;
        if (type == 2) {
            apex = next_left;
            list->At(i).on_path = true;
            list->At(i).point = apex;
            left = apex;
            right = apex;
            continue;
        }
        const UnkPoint_l285a58& next_right = list->At(i).right;
        if (TriArea(apex, right, next_right) <= 0.0f) {
            if (Same(apex, right) || TriArea(apex, left, next_right) >= 0.0f) {
                right = next_right;
                right_index = i;
            } else {
                // The right end crossed the left one: the left end is the next turn.
                UnkPortal_l285a58& turn = list->At(left_index);
                turn.on_path = true;
                turn.point = left;
                apex = left;
                right = left;
                right_index = left_index;
                i = left_index;
                continue;
            }
        }
        if (TriArea(apex, left, next_left) >= 0.0f) {
            if (Same(apex, left) || TriArea(apex, right, next_left) <= 0.0f) {
                left = next_left;
                left_index = i;
            } else {
                // The left end crossed the right one: the right end is the next turn.
                UnkPortal_l285a58& turn = list->At(right_index);
                turn.on_path = true;
                turn.point = right;
                apex = right;
                left = right;
                left_index = right_index;
                i = right_index;
            }
        }
    }
    UnkPortal_l285a58& last = list->Back();
    last.point = last.left;
    last.on_path = true;
}
