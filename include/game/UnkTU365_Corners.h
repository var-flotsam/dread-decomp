#pragma once

// UnkTU365: the corners of tile outlines in a doubly linked list sorted by height, as two passes build it
// (fn_7100297468 over a region's outlines, fn_71002a3088 over one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTileOutline.h"
#include "types.h"

// A 2D segment (base/math/UnkSegment2D.h) at the size its constructor writes: UnkSegment2D has one word more
// after the cached length.
struct UnkSegment_l297468 {
    base::math::CVector2D start;
    base::math::CVector2D end;
    f32 length;

    UnkSegment_l297468(const base::math::CVector2D& s, const base::math::CVector2D& e) {
        new (this) UnkSegment2D(s, e);
    }
};
static_assert(sizeof(UnkSegment_l297468) == 0x14, "UnkSegment_l297468 layout");

struct UnkPoint_l297468 {
    f32 x;
    f32 y;
    UnkPoint_l297468() {}
    UnkPoint_l297468(const UnkPoint_l297468& o) : x(o.x), y(o.y) {}
};

// A corner of an outline: the end of edge `index`.
struct UnkCorner_l297468 {
    UnkPoint_l297468 point;   // 0x0
    UnkTileOutline* outline;  // 0x8
    u32 index;                // 0x10
    u32 kind;                 // 0x14
};

// A doubly linked list of corners, its nodes from an allocator.
struct UnkCornerList_l297468 {
    struct Node {
        UnkCorner_l297468 value;  // 0x0
        Node* next;               // 0x18
        Node* prev;               // 0x20
    };
    void* vtable;                // 0x0
    u32 count;                   // 0x8
    Node* head;                  // 0x10
    Node* tail;                  // 0x18
    u32 flags;                   // 0x20
    base::IAllocator* allocator;  // 0x28

    explicit UnkCornerList_l297468(u32 flags)
        : count(0), head(nullptr), tail(nullptr), flags(flags), allocator(GetDefaultAllocator()) {}
    ~UnkCornerList_l297468() { Clear(); }

    void Clear() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    Node* NewNode(const UnkCorner_l297468& value) {
        Node* node = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (node) {
            new (&node->value) UnkCorner_l297468(value);
            node->next = nullptr;
            node->prev = nullptr;
        }
        return node;
    }

    void PushBack(const UnkCorner_l297468& value) {
        Node* node = NewNode(value);
        if (!node)
            return;
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
            ++count;
        }
    }

    void InsertBefore(Node* pos, const UnkCorner_l297468& value) {
        Node* node = NewNode(value);
        if (!node)
            return;
        Node* prev = pos->prev;
        pos->prev = node;
        node->next = pos;
        node->prev = prev;
        if (prev)
            prev->next = node;
        else
            head = node;
        ++count;
    }
};

static inline const base::math::CVector2D& XY_l297468(const UnkTilePoint& point) {
    return reinterpret_cast<const base::math::CVector2D&>(point);
}

static inline const base::math::CVector2D& XY_l297468(const UnkPoint_l297468& point) {
    return reinterpret_cast<const base::math::CVector2D&>(point);
}

// An open outline has one edge fewer than it has points.
static inline u32 EdgeCount_l297468(const UnkTileOutline* outline) {
    bool open = !outline->field_0x2c;
    u32 count = outline->points.count;
    return count - (open && count != 0);
}

static inline UnkSegment_l297468 Edge_l297468(const UnkTileOutline* outline, u32 index) {
    const base::global::CRntVector<UnkTilePoint>& points = outline->points;
    const UnkTilePoint* start = &points.data[index];
    const UnkTilePoint* end = points.count - 1 == index ? points.data : &points.data[index + 1];
    return UnkSegment_l297468(XY_l297468(*start), XY_l297468(*end));
}

// Whether `a` and `b` are within a tenth of each other.
static inline bool IsLevel_l297468(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

// Whether `a` comes before `b`: by x when they are level.
inline bool Before_l297468(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return IsLevel_l297468(a.y, b.y) ? a.x > b.x : a.y < b.y;
}

// Adds `corner` before the first one it comes before.
static inline void Insert_l297468(UnkCornerList_l297468* list, const UnkCorner_l297468& corner) {
    if (list->count == 0) {
        list->PushBack(corner);
        return;
    }
    for (UnkCornerList_l297468::Node* node = list->head; node; node = node->next) {
        if (Before_l297468(XY_l297468(node->value.point), XY_l297468(corner.point))) {
            list->InsertBefore(node, corner);
            return;
        }
    }
    list->PushBack(corner);
}
