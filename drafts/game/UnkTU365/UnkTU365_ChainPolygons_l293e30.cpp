// Unit 365 (tools/tu_map.py, hint navmesh::CNavMeshGenerator): chains a list of loose segments into closed
// polygons: from each remaining segment, follows the best-turning segment that starts where the last one
// ends until the chain returns to its first point, then adds the polygon.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkVec4fE;
bool fn_7100125b70(const UnkVec4fE* a, const UnkVec4fE* b);

// A copy of a segment with its cached length cleared.
inline void CopySegment_l293e30(UnkSegment2D& dst, const UnkSegment2D& src) {
    dst.start.x = src.start.x;
    dst.start.y = src.start.y;
    dst.end.x = src.end.x;
    dst.end.y = src.end.y;
    dst.field_0x10 = -1.0f;
}

inline void ClearSegment_l293e30(UnkSegment2D& segment) {
    segment.start = CVector2D{0.0f, 0.0f};
    segment.end = CVector2D{0.0f, 0.0f};
    segment.field_0x10 = -1.0f;
}

// A singly linked list of segments, its nodes from an allocator.
struct UnkSegmentList_l293e30 {
    struct Node {
        UnkSegment2D value;
        Node* next;
    };
    u64 field_0x0;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkSegmentList_l293e30(const UnkSegmentList_l293e30& other)
        : count(0), head(nullptr), tail(nullptr), allocator(other.allocator), flags(other.flags) {
        for (Node* n = other.head; n; n = n->next)
            PushBack(n->value);
    }

    void PushBack(const UnkSegment2D& value) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        CopySegment_l293e30(n->value, value);
        n->next = nullptr;
        if (count == 0) {
            count = 1;
            head = tail = n;
        } else {
            tail->next = n;
            ++count;
            tail = n;
            n->next = nullptr;
        }
    }

    // Removes the first segment equal to `value`.
    void Remove(const UnkSegment2D& value) {
        for (Node* node = head; node; node = node->next) {
            if (fn_7100125b70(reinterpret_cast<const UnkVec4fE*>(&node->value),
                              reinterpret_cast<const UnkVec4fE*>(&value))) {
                Remove(node);
                return;
            }
        }
    }

    void Remove(Node* node) {
        Node* prev = nullptr;
        Node* it = head;
        while (it) {
            Node* next = it->next;
            if (it == node) {
                if (prev)
                    prev->next = next;
                else
                    head = next;
                if (--count == 0)
                    head = tail = nullptr;
                allocator->Free(node);
                return;
            }
            prev = it;
            it = next;
        }
    }
};

// The vertex array of a polygon, in base::global::CRntVector's layout.
struct UnkNavVertices_l293e30 {
    base::math::Vector3* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkNavVertices_l293e30(u32 flags)
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkNavVertices_l293e30(const UnkNavVertices_l293e30& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
    }
    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// A polygon: its vertex array, then the cached length, flags, bounds and winding state.
struct UnkNavPolygon_l293e30 {
    UnkNavVertices_l293e30 vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d
    u8 pad_0x2e[2];
    u64 bounds_min;  // 0x30, two floats
    u64 bounds_max;  // 0x38, two floats
    u32 state;       // 0x40
    u32 pad_0x44;

    UnkNavPolygon_l293e30()
        : vertices(7), field_0x28(0.0f), closed(false), dirty(true), bounds_min(0x7f7fffff7f7fffffull),
          bounds_max(0xff7fffffff7fffffull), state(0) {}

    UnkNavPolygon_l293e30(const UnkNavPolygon_l293e30& other) : vertices(other.vertices) {
        field_0x28 = other.field_0x28;
        closed = other.closed;
        dirty = true;
        bounds_min = 0x7f7fffff7f7fffffull;
        bounds_max = 0xff7fffffff7fffffull;
        state = other.state;
    }

    ~UnkNavPolygon_l293e30() { vertices.Free(); }

    void AddVertex(const CVector2D& position) {
        CVector3D point = {position.x, position.y, 0.0f};
        fn_7100118b94(this, reinterpret_cast<UnkVec3_71003e6530*>(&point));
    }
};
static_assert(sizeof(UnkNavPolygon_l293e30) == 0x48, "UnkNavPolygon_l293e30 layout");

// The generated polygons: an array in base::global::CRntVector's layout, then a changed flag.
struct UnkNavPolygonSet_l293e30 {
    UnkNavPolygon_l293e30* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
    u8 pad_0x28[0x10];
    bool changed;  // 0x38

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");
};

inline bool IsNear_l293e30(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

inline bool IsNear_l293e30(const CVector2D& a, const CVector2D& b) {
    return IsNear_l293e30(a.x, b.x) && IsNear_l293e30(a.y, b.y);
}

inline CVector2D Direction_l293e30(const UnkSegment2D& segment) {
    CVector2D d;
    d.x = segment.end.x - segment.start.x;
    d.y = segment.end.y - segment.start.y;
    f32 length = sqrtf(d.x * d.x + d.y * d.y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        d.x *= inv;
        d.y *= inv;
    }
    return d;
}

// Takes out of the list the segment that starts where `current` ends and turns the furthest to its left.
static inline bool TakeNext_l293e30(UnkSegmentList_l293e30& segments, const UnkSegment2D& current, UnkSegment2D* next) {
    CVector2D dir = Direction_l293e30(current);
    UnkVec2Result normal = fn_7100125e78(&current);
    UnkSegment2D best;
    ClearSegment_l293e30(best);
    f32 best_score = -3.40282347e+38f;
    for (UnkSegmentList_l293e30::Node* node = segments.head; node; node = node->next) {
        const UnkSegment2D& segment = node->value;
        if (!IsNear_l293e30(current.end, segment.start))
            continue;
        CVector2D next_dir = Direction_l293e30(segment);
        f32 cos = dir.x * -next_dir.x + dir.y * -next_dir.y;
        f32 side = next_dir.x * normal.x + next_dir.y * normal.y;
        f32 score = (!IsNear_l293e30(side, 0.0f) && side > 0.0f ? cos + 3.0f : 1.0f - cos) * 0.25f;
        if (score > best_score) {
            fn_7100125b44(&best, &segment);
            best_score = score;
        }
    }
    if (best_score == -3.40282347e+38f)
        return false;
    fn_7100125b44(next, &best);
    segments.Remove(best);
    return true;
}

// Appends a copy of the polygon, growing the array to the next multiple of its step.
static inline void AddPolygon_l293e30(UnkNavPolygonSet_l293e30* polygons, const UnkNavPolygon_l293e30& polygon) {
    u32 count = polygons->count;
    u32 capacity = polygons->capacity;
    if (capacity <= count && polygons->step != 0)
        capacity = (count / polygons->step + 1) * polygons->step;
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        for (;;) {
        }
    polygons->Reserve(capacity);
    new (&polygons->data[polygons->count]) UnkNavPolygon_l293e30(polygon);
    ++polygons->count;
    polygons->changed = true;
}

void fn_7100293e30(void* self, const UnkSegmentList_l293e30* input, UnkNavPolygonSet_l293e30* polygons) {
    UnkSegmentList_l293e30 segments(*input);
    while (segments.head) {
        UnkSegment2D first;
        CopySegment_l293e30(first, segments.head->value);
        segments.Remove(segments.head);
        UnkNavPolygon_l293e30 polygon;
        fn_7100119f98(reinterpret_cast<UnkTileOutline*>(&polygon), true);
        UnkSegment2D current;
        CopySegment_l293e30(current, first);
        for (;;) {
            polygon.AddVertex(current.start);
            if (IsNear_l293e30(current.end, first.start)) {
                AddPolygon_l293e30(polygons, polygon);
                break;
            }
            UnkSegment2D next;
            ClearSegment_l293e30(next);
            if (!TakeNext_l293e30(segments, current, &next))
                break;
            fn_7100125b44(&current, &next);
        }
    }
}
