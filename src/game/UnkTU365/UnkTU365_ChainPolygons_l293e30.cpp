// Unit 365 (tools/tu_map.py, hint navmesh::CNavMeshGenerator): chains a list of loose segments into closed
// polygons: from each remaining segment, follows the best-turning segment that starts where the last one
// ends until the chain returns to its first point, then adds the polygon. A chain that does not is dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "game/UnkTU365.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A segment, its cached length cleared.
struct UnkSegment_l293e30 : UnkSegment2D {
    UnkSegment_l293e30() {
        start = CVector2D{0.0f, 0.0f};
        end = CVector2D{0.0f, 0.0f};
        field_0x10 = -1.0f;
    }
    UnkSegment_l293e30(const UnkSegment2D& other) { Set(other); }
    UnkSegment_l293e30(const UnkSegment_l293e30& other) { Set(other); }
    void Set(const UnkSegment2D& other) {
        start.x = other.start.x;
        start.y = other.start.y;
        end.x = other.end.x;
        end.y = other.end.y;
        field_0x10 = -1.0f;
    }
};

struct UnkSegmentNode_l293e30 {
    UnkSegment_l293e30 value;
    UnkSegmentNode_l293e30* next;  // 0x18

    explicit UnkSegmentNode_l293e30(const UnkSegment2D& v) : value(v), next(nullptr) {}
};

inline bool IsSame_l293e30(const UnkSegment2D& a, const UnkSegment2D& b) {
    return fn_7100125b70(reinterpret_cast<const UnkVec4fE*>(&a), reinterpret_cast<const UnkVec4fE*>(&b));
}

// A list of segments. Its iterator points at a node's value.
struct UnkSegmentList_l293e30 : base::UnkVtableList<UnkSegmentNode_l293e30> {
    using Node = UnkSegmentNode_l293e30;

    struct Iterator {
        UnkSegment_l293e30* value;

        explicit Iterator(Node* node) : value(reinterpret_cast<UnkSegment_l293e30*>(node)) {}
        Node* GetNode() const { return reinterpret_cast<Node*>(value); }
        UnkSegment_l293e30& operator*() const { return *value; }
        bool operator!=(const Iterator& other) const { return value != other.value; }
        Iterator& operator++() {
            *this = Iterator(GetNode()->next);
            return *this;
        }
    };

    UnkSegmentList_l293e30(const UnkSegmentList_l293e30& other) {
        count = 0;
        head = nullptr;
        allocator = other.allocator;
        flags = other.flags;
        tail = nullptr;
        for (Iterator it = other.begin(); it != other.end(); ++it)
            Add(*it);
    }
    ~UnkSegmentList_l293e30() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            allocator->Free(node);
            node = next;
        }
    }

    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

    void Add(const UnkSegment2D& value) {
        void* memory = allocator->Allocate(sizeof(Node), 8, flags);
        if (!memory)
            return;
        Node* node = new (memory) Node(value);
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            tail = node;
            ++count;
            node->next = nullptr;
        }
    }

    // Takes the node out of the list.
    Iterator Erase(Iterator position) {
        Node* node = position.GetNode();
        Node* previous = nullptr;
        for (Node* at = head; at;) {
            Node* next = at->next;
            if (at == node) {
                if (previous)
                    previous->next = next;
                else
                    head = next;
                if (--count == 0)
                    head = nullptr;
                allocator->Free(node);
                return Iterator(next);
            }
            previous = at;
            at = next;
        }
        return end();
    }

    // Removes the first segment equal to `value`.
    void Remove(const UnkSegment2D& value) {
        for (Iterator it = begin(); it != end(); ++it) {
            if (IsSame_l293e30(*it, value)) {
                Erase(it);
                return;
            }
        }
    }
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
    UnkSegment_l293e30 best;
    f32 best_score = -3.40282347e+38f;
    for (UnkSegmentList_l293e30::Iterator it = segments.begin(); it != segments.end(); ++it) {
        const UnkSegment2D& segment = *it;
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

// Chains the segments, taking them out of the list; the polygons that close go to `polygons`.
static void ChainPolygons_l293e30(UnkSegmentList_l293e30 segments, UnkPolygonArray_710028f12c* polygons) {
    while (segments.begin() != segments.end()) {
        UnkSegment_l293e30 first(*segments.begin());
        segments.Erase(segments.begin());
        UnkPolygon_710028f12c polygon;
        polygon.SetClosed();
        UnkSegment_l293e30 current(first);
        for (;;) {
            polygon.AddVertex({current.start.x, current.start.y, 0.0f});
            if (IsNear_l293e30(current.end, first.start)) {
                polygons->Add(polygon);
                break;
            }
            UnkSegment_l293e30 next;
            if (!TakeNext_l293e30(segments, current, &next))
                break;
            fn_7100125b44(&current, &next);
        }
    }
}

void fn_7100293e30(UnkNoArg, const UnkSegmentList_l293e30* input, UnkTileOutlineList* polygons) {
    ChainPolygons_l293e30(*input, reinterpret_cast<UnkPolygonArray_710028f12c*>(polygons));
}
