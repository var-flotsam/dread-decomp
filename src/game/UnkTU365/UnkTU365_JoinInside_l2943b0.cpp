// build-flags: debug-info
// Unit 365 (navmesh::CNavMeshGenerator): passes each polygon of a list that lies inside the set `to` on to
// fn_710028dbe0 with its vertices reversed, retries the ones that returned false for as long as that takes any,
// and adds the polygons that do not lie inside as they are.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavGenerator_ovb0229;
struct UnkPathCopy_b0255;
struct UnkPolygonList_d52fcc;
struct UnkPoint2D_d52bd0;
struct UnkPolygon_l28f12c;

bool fn_71001247c8(const UnkPolygonList_d52fcc* polygons, const UnkPoint2D_d52bd0* point);
void fn_7100126550(const UnkSegment2D* seg1, const UnkSegment2D* seg2, f32* dist, f32* s, f32* t,
                   CVector2D* closest1, CVector2D* closest2);
bool fn_710028dbe0(UnkNavGenerator_ovb0229* self, UnkPolygon_l28f12c* outline, UnkPolygonArray_710028f12c** out,
                   UnkPolygonArray_710028f12c** set, bool keep);

// A list node: the value, then the next node.
template <class T>
struct UnkListNode_l2943b0 {
    T value;
    UnkListNode_l2943b0* next;
    explicit UnkListNode_l2943b0(const T& v) : value(v), next(nullptr) {}
};

// A list of values. Its iterator points at a node's value.
template <class T>
struct UnkList_l2943b0 : base::UnkLinkedList<UnkListNode_l2943b0<T>> {
    using Node = UnkListNode_l2943b0<T>;

    struct Iterator {
        T* value;

        explicit Iterator(Node* node) : value(reinterpret_cast<T*>(node)) {}
        Node* GetNode() const { return reinterpret_cast<Node*>(value); }
        T& operator*() const { return *value; }
        bool operator!=(const Iterator& other) const { return value != other.value; }
        Iterator& operator++() {
            *this = Iterator(GetNode()->next);
            return *this;
        }
    };

    UnkList_l2943b0() {
        this->count = 0;
        this->head = nullptr;
        this->tail = nullptr;
        this->allocator = GetDefaultAllocator();
        this->flags = 0x13;
    }
    ~UnkList_l2943b0() {
        for (Node* node = this->head; node;) {
            Node* next = node->next;
            node->~Node();
            this->allocator->Free(node);
            node = next;
        }
    }

    Iterator begin() const { return Iterator(this->head); }
    Iterator end() const { return Iterator(nullptr); }

    void Add(const T& value) {
        void* memory = this->allocator->Allocate(sizeof(Node), 8, this->flags);
        if (memory)
            this->PushBack(new (memory) Node(value));
    }

    bool Contains(const T& value) const {
        for (Iterator it = begin(); it != end(); ++it) {
            if (*it == value)
                return true;
        }
        return false;
    }

    // Takes the value out; returns the place after it.
    Iterator Erase(Iterator position) {
        Node* node = position.GetNode();
        Node* previous = nullptr;
        for (Node* at = this->head; at;) {
            Node* next = at->next;
            if (at == node) {
                if (previous)
                    previous->next = next;
                else
                    this->head = next;
                if (--this->count == 0)
                    this->head = nullptr;
                node->~Node();
                this->allocator->Free(node);
                return Iterator(next);
            }
            previous = at;
            at = next;
        }
        return end();
    }
};

static inline CVector2D Scaled_l2943b0(const CVector2D& v, f32 s) {
    CVector2D result = {v.x * s, v.y * s};
    return result;
}

inline bool Inside_l2943b0(UnkPolygonArray_710028f12c* set, const CVector2D& point) {
    return fn_71001247c8(reinterpret_cast<const UnkPolygonList_d52fcc*>(set),
                         reinterpret_cast<const UnkPoint2D_d52bd0*>(&point));
}

inline bool IsNear_l2943b0(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

inline void Clear_l2943b0(UnkPolygonArray_710028f12c* set) {
    for (u32 i = 0; i < set->count; ++i)
        set->data[i].~UnkPolygon_710028f12c();
    set->count = 0;
    set->field_0x38 = true;
}

inline void Swap_l2943b0(UnkPolygonArray_710028f12c*& a, UnkPolygonArray_710028f12c*& b) {
    UnkPolygonArray_710028f12c* old = a;
    a = b;
    b = old;
}

inline const CVector2D& XY_l2943b0(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

bool fn_71002943b0(UnkNavGenerator_ovb0229* self, UnkPolygonArray_710028f12c** from,
                   UnkPolygonArray_710028f12c** to, UnkPolygonArray_710028f12c* merged) {
    UnkList_l2943b0<u32> outside;
    UnkList_l2943b0<UnkPolygon_710028f12c> pending;
    for (u32 i = 0; i < merged->count; ++i) {
        UnkPolygon_710028f12c polygon(merged->data[i]);
        // Inside: every vertex, and the point half way from the middle of the first edge, along its normal, to the
        // nearest other edge.
        bool inside = true;
        for (u32 v = polygon.EdgeCount() - 1; v < polygon.EdgeCount(); --v) {
            if (!Inside_l2943b0(*to, polygon.Position(v))) {
                inside = false;
                break;
            }
        }
        if (inside && polygon.EdgeCount() >= 2) {
            UnkSegment2D first = polygon.Edge(0);
            CVector2D middle = Scaled_l2943b0(first.start + first.end, 0.5f);
            UnkVec2Result normal = fn_7100125e78(&first);
            UnkSegment2D ray(middle, middle + Scaled_l2943b0(XY_l2943b0(normal), 3000.0f));
            f32 nearest = 3.40282347e+38f;
            CVector2D hit = {0.0f, 0.0f};
            for (u32 e = 1; e < polygon.EdgeCount(); ++e) {
                UnkSegment2D edge = polygon.Edge(e);
                f32 distance;
                f32 s;
                f32 t;
                CVector2D on_ray = {0.0f, 0.0f};
                CVector2D on_edge = {0.0f, 0.0f};
                fn_7100126550(&ray, &edge, &distance, &s, &t, &on_ray, &on_edge);
                if (IsNear_l2943b0(distance, 0.0f, 1.0f) && nearest > distance) {
                    nearest = distance;
                    hit = on_edge;
                }
            }
            f32 length = Length(hit - middle);
            CVector2D point = middle + Scaled_l2943b0(Scaled_l2943b0(XY_l2943b0(normal), length), 0.5f);
            inside = Inside_l2943b0(*to, point);
        }
        if (inside) {
            UnkPolygon_710028f12c reversed;
            reversed.SetClosed();
            for (u32 v = polygon.EdgeCount() - 1; v < polygon.EdgeCount(); --v)
                reversed.AddVertex(polygon.vertices.data[v]);
            if (!fn_710028dbe0(self, reinterpret_cast<UnkPolygon_l28f12c*>(&reversed), from, to, false))
                pending.Add(reversed);
            Swap_l2943b0(*from, *to);
            Clear_l2943b0(*from);
        } else {
            outside.Add(i);
        }
    }
    while (pending.count != 0) {
        u32 before = pending.count;
        for (auto it = pending.begin(); it != pending.end();) {
            if (fn_710028dbe0(self, reinterpret_cast<UnkPolygon_l28f12c*>(&*it), from, to, false))
                it = pending.Erase(it);
            else
                ++it;
            Swap_l2943b0(*from, *to);
            Clear_l2943b0(*from);
        }
        if (before == pending.count) {
            (*to)->Add(*pending.begin());
            pending.Erase(pending.begin());
        }
    }
    for (u32 i = 0; i < merged->count; ++i) {
        if (outside.Contains(i))
            continue;
        UnkPolygon_710028f12c polygon(merged->data[i]);
        bool present = false;
        for (u32 k = 0; k < (*to)->count; ++k) {
            bool same = fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(&(*to)->data[k]), &polygon);
            present |= same;
            if (same)
                break;
        }
        if (!present)
            (*to)->Add(polygon);
    }
    return false;
}
