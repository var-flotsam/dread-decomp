// Unit 2177: casts a cone of rays (a fan of points around a centre) against the collision tree. Cuts the
// outlines of what the cone meets to it, gathers their corners by their angle around the centre, and joins them
// into the one outline that is left visible.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdio.h>

#include <algorithm>
#include <new>

#include "base/RefCounted.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CAbilityMultiLockon.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkElem188.h"
#include "game/UnkGameManager.h"
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2177.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkTilePoint.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a2e230[];  // vtable of the visitor that keeps every hit
extern char g_unk_7101aa4fb0[];   // vtable of the search's shape list

struct UnkBoxShape_d52bd0;
UnkPoint2D_d52bd0 fn_7100d5e52c(const UnkBoxShape_d52bd0* box);

struct UnkVec2_lc66c60 {
    UnkVec2_lc66c60() : x(0.0f), y(0.0f) {}
    UnkVec2_lc66c60(f32 x_, f32 y_) : x(x_), y(y_) {}
    // The 3D vector's x and y.
    explicit UnkVec2_lc66c60(const Vector3& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), reinterpret_cast<const CVector3D*>(&v));
    }
    UnkVec2_lc66c60(const UnkVec2_lc66c60& o) : x(o.x), y(o.y) {}
    UnkVec2_lc66c60& operator=(const UnkVec2_lc66c60& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    f32 x;
    f32 y;
};

inline bool IsApart(f32 a, f32 b, f32 tolerance) {
    return a - tolerance > b || a + tolerance < b;
}

inline bool operator==(const UnkVec2_lc66c60& a, const UnkVec2_lc66c60& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

inline bool operator!=(const UnkVec2_lc66c60& a, const UnkVec2_lc66c60& b) {
    return IsApart(a.x, b.x, g_unk_7101647774) || IsApart(a.y, b.y, g_unk_7101647774);
}

inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

inline bool IsNear(const UnkVec2_lc66c60& a, const UnkVec2_lc66c60& b, f32 tolerance) {
    return IsNear(a.x, b.x, tolerance) && IsNear(a.y, b.y, tolerance);
}

// Whether the angle runs straight along the axis, either way.
inline bool IsStraight(f32 angle) {
    return IsNear(angle, -1.0f, 0.0001f) || IsNear(angle, 1.0f, 0.0001f);
}

inline f32 Dot(const UnkVec2_lc66c60& a, const UnkVec2_lc66c60& b) {
    return a.x * b.x + a.y * b.y;
}

inline f32 Square(f32 v) {
    return v * v;
}

inline f32 DistSq(const UnkVec2_lc66c60& a, const UnkVec2_lc66c60& b) {
    return Square(a.x - b.x) + Square(a.y - b.y);
}

inline f32 Length(const UnkVec2_lc66c60& v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

// The unit vector from one point to another (zero when they are the same).
inline UnkVec2_lc66c60 DirectionTo(const UnkVec2_lc66c60& from, const UnkVec2_lc66c60& to) {
    UnkVec2_lc66c60 d(to.x - from.x, to.y - from.y);
    f32 length = Length(d);
    if (length != 0.0f) {
        d.x /= length;
        d.y /= length;
    }
    return d;
}

inline f32 RoundToInteger(f32 v) {
    return v >= 0.0f ? floorf(v + 0.5f) : ceilf(v - 0.5f);
}

// A cosine to three places, or to six near the ends of its range, where it changes slowly.
inline f32 RoundCosine(f32 v) {
    if (v > 0.97f || v < -0.97f)
        return RoundToInteger(v * 1000000.0f) * 0.000001f;
    return RoundToInteger(v * 1000.0f) * 0.001f;
}

static inline f32 RoundCosineCoarse(f32 v) {
    return RoundToInteger(v * 1000.0f) * 0.001f;
}

// A segment that computes its length anew after a copy.
struct UnkEdge_lc66c60 : UnkSegment2D {
    UnkEdge_lc66c60() {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
    }
    UnkEdge_lc66c60(const UnkVec2_lc66c60& s, const UnkVec2_lc66c60& e)
        : UnkSegment2D(reinterpret_cast<const CVector2D&>(s), reinterpret_cast<const CVector2D&>(e)) {}
    UnkEdge_lc66c60(const CVector2D& s, const CVector2D& e) : UnkSegment2D(s, e) {}
    UnkEdge_lc66c60(const UnkEdge_lc66c60& o) {
        start.x = o.start.x;
        start.y = o.start.y;
        end.x = o.end.x;
        end.y = o.end.y;
        field_0x10 = -1.0f;
    }

    UnkEdge_lc66c60& operator=(const UnkEdge_lc66c60& o) {
        fn_7100125b44(this, &o);
        return *this;
    }

    const UnkVec2_lc66c60& Start() const { return reinterpret_cast<const UnkVec2_lc66c60&>(start); }
    const UnkVec2_lc66c60& End() const { return reinterpret_cast<const UnkVec2_lc66c60&>(end); }
    bool Touches(const UnkVec2_lc66c60& p) const {
        return fn_7100125c64(this, reinterpret_cast<const CVector2D*>(&p), false, 1.0f);
    }
};
static_assert(sizeof(UnkEdge_lc66c60) == 0x14, "UnkEdge_lc66c60 layout");

// The unit direction of a segment (zero for an empty one).
static inline UnkVec2_lc66c60 Direction(const UnkEdge_lc66c60& edge) {
    UnkVec2_lc66c60 d(edge.end.x - edge.start.x, edge.end.y - edge.start.y);
    f32 length = Length(d);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        d.x *= inverse;
        d.y *= inverse;
    }
    return d;
}

// An outline's points, laid out as the base::global::CRntVector<UnkTilePoint> of UnkTileOutline.
struct UnkOutlinePoints_lc66c60 {
    UnkTilePoint* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    UnkOutlinePoints_lc66c60()
        : data(nullptr), count(0), capacity(0), step(10), grow_on_access(true), flags(7),
          allocator(GetDefaultAllocator()) {}
    // The array's copy constructor (fn_710011d8b4).
    UnkOutlinePoints_lc66c60(const UnkOutlinePoints_lc66c60& o) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&o));
    }
    ~UnkOutlinePoints_lc66c60() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
static_assert(sizeof(UnkOutlinePoints_lc66c60) == 0x28, "UnkOutlinePoints_lc66c60 layout");

// An outline: a run of points, closed or open, and its bounds, which a copy computes again.
struct UnkOutline_lc66c60 {
    UnkOutlinePoints_lc66c60 points;
    f32 field_0x28;
    u8 closed;       // 0x2c
    bool box_dirty;  // 0x2d
    CVector2D min;   // 0x30
    CVector2D max;   // 0x38
    u32 field_0x40;

    UnkOutline_lc66c60()
        : field_0x28(0.0f), closed(0), box_dirty(true), min{3.4028235e38f, 3.4028235e38f},
          max{-3.4028235e38f, -3.4028235e38f}, field_0x40(0) {}
    UnkOutline_lc66c60(const UnkOutline_lc66c60& o)
        : points(o.points), field_0x28(o.field_0x28), closed(o.closed), box_dirty(true),
          min{3.4028235e38f, 3.4028235e38f}, max{-3.4028235e38f, -3.4028235e38f}, field_0x40(o.field_0x40) {}

    UnkTileOutline* Get() { return reinterpret_cast<UnkTileOutline*>(this); }

    void Add(const UnkVec2_lc66c60& p) {
        UnkTilePoint point;
        point.x = p.x;
        point.y = p.y;
        point.z = 0.0f;
        fn_7100118b94(this, reinterpret_cast<UnkVec3_71003e6530*>(&point));
    }
    void Close() { fn_7100119f98(Get(), true); }

    u32 EdgeCount() const { return points.count - ((closed == 0) & (points.count != 0)); }
    u32 LastEdge() const { return EdgeCount() - 1; }
    u32 NextEdge(u32 i) const { return LastEdge() == i ? 0 : i + 1; }
    u32 PreviousEdge(u32 i) const { return (i != 0 ? i : EdgeCount()) - 1; }
    const UnkVec2_lc66c60& PointAt(u32 i) const { return reinterpret_cast<const UnkVec2_lc66c60&>(points.data[i]); }
    const UnkVec2_lc66c60& EdgeEnd(u32 i) const { return points.count - 1 == i ? PointAt(0) : PointAt(i + 1); }
    UnkEdge_lc66c60 Edge(u32 i) const {
        return UnkEdge_lc66c60(reinterpret_cast<const CVector2D&>(PointAt(i)),
                               reinterpret_cast<const CVector2D&>(EdgeEnd(i)));
    }

    // The edge after edge `i`, or the empty one at its end when the outline stops there.
    inline UnkEdge_lc66c60 EdgeAfter(u32 i) const {
        if (closed || LastEdge() > i)
            return Edge(NextEdge(i));
        UnkEdge_lc66c60 edge = Edge(i);
        return UnkEdge_lc66c60(edge.End(), edge.End());
    }
    // The edge before edge `i`, or the empty one at its start when the outline begins there.
    inline UnkEdge_lc66c60 EdgeBefore(u32 i) const {
        if ((i != 0) | (closed != 0))
            return Edge(PreviousEdge(i));
        UnkEdge_lc66c60 edge = Edge(0);
        return UnkEdge_lc66c60(edge.Start(), edge.Start());
    }
};
static_assert(sizeof(UnkOutline_lc66c60) == 0x48, "UnkOutline_lc66c60 layout");

struct UnkPathCopy_b0255;
bool fn_7100118ef0(UnkPathCopy_b0255* path, void* target);

inline bool IsInside(const UnkOutline_lc66c60* outline, const UnkOutline_lc66c60* other) {
    return fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(const_cast<UnkOutline_lc66c60*>(outline)),
                         const_cast<UnkOutline_lc66c60*>(other));
}

// The outlines cut so far: a singly linked list that owns its nodes.
struct UnkOutlineList_lc66c60 {
    struct Node {
        UnkOutline_lc66c60 outline;
        Node* next;  // 0x48

        explicit Node(const UnkOutline_lc66c60& o) : outline(o), next(nullptr) {}
    };
    // Walks the nodes.
    struct Iterator {
        Node* node;

        explicit Iterator(Node* n) : node(n) {}

        bool IsEnd() const { return node == nullptr; }
        void Next() { node = node->next; }
    };

    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkOutlineList_lc66c60() : count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()), flags(0x13) {}
    ~UnkOutlineList_lc66c60() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            node->~Node();
            allocator->Free(node);
            node = next;
        }
    }

    const UnkOutline_lc66c60* Last() const { return &tail->outline; }

    void PushBack(const UnkOutline_lc66c60& outline) {
        void* memory = allocator->Allocate(sizeof(Node), 8, flags);
        if (memory) {
            Node* node = new (memory) Node(outline);
            if (count == 0) {
                head = node;
                tail = node;
                count = 1;
            } else {
                tail->next = node;
                node->next = nullptr;
                tail = node;
                ++count;
            }
        }
    }

    Node* NodeAt(u32 index) {
        Node** link = &head;
        for (u32 i = 0; i != count; ++i) {
            if (i == index)
                return *link;
            link = &(*link)->next;
        }
        return nullptr;
    }
    UnkOutline_lc66c60* At(u32 index) { return &NodeAt(index)->outline; }

    void RemoveAfter(Iterator at, u32 index) {
        Node* prev = nullptr;
        Node* node = at.node;
        for (u32 i = 0; node; ++i) {
            Node* next = node->next;
            if (i == index) {
                if (prev) {
                    prev->next = next;
                    if (node == tail)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                node->~Node();
                allocator->Free(node);
                return;
            }
            prev = node;
            node = next;
        }
    }
    void PopBack() {
        Iterator first(head);
        if (count != 0)
            RemoveAfter(first, count - 1);
    }
    Iterator Begin() const { return Iterator(head); }
    void Remove(Node* node) {
        Node* prev = nullptr;
        for (Node* cur = head; cur;) {
            Node* next = cur->next;
            if (cur == node) {
                if (prev) {
                    prev->next = next;
                    if (node == tail)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                node->~Node();
                allocator->Free(node);
                return;
            }
            prev = cur;
            cur = next;
        }
    }
};

// A corner, or a place on an outline's edge, at its angle around the centre.
struct UnkRecord_lc66c60 {
    UnkRecord_lc66c60() : side(0), angle(0.0f), outline(nullptr), edge(0), used(false), valid(false) {}
    UnkRecord_lc66c60(UnkVec2_lc66c60 p, u32 s, f32 a, const UnkOutline_lc66c60* o, u32 e)
        : pos(p), side(s), angle(a), outline(o), edge(e), used(false), valid(true) {}
    UnkRecord_lc66c60(UnkVec2_lc66c60 p, u32 s, f32 a, const UnkOutline_lc66c60* o, u32 e, UnkVec2_lc66c60 moved)
        : pos(p), side(s), angle(a), outline(o), edge(e), offset(moved), used(false), valid(true) {}

    UnkVec2_lc66c60 pos;
    u32 side;
    f32 angle;
    const UnkOutline_lc66c60* outline;  // 0x10
    u32 edge;                           // 0x18
    UnkVec2_lc66c60 offset;             // 0x1c
    bool used;                          // 0x24
    bool valid;
};
static_assert(sizeof(UnkRecord_lc66c60) == 0x28, "UnkRecord_lc66c60 layout");

inline bool operator==(const UnkRecord_lc66c60& a, const UnkRecord_lc66c60& b) {
    return IsNear(a.pos.x, b.pos.x, 1.0f) && IsNear(a.pos.y, b.pos.y, 1.0f) && a.angle == b.angle &&
           a.outline == b.outline;
}

// An in-place array: the values follow the count, at a multiple of four.
template <class T, u32 N>
struct UnkInPlaceArray_lc66c60 {
    UnkInPlaceArray_lc66c60() : count(0) {}
    ~UnkInPlaceArray_lc66c60() {
        for (u64 i = 0; i < count; ++i)
            begin()[i].~T();
        count = 0;
    }

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
    T& Last() { return begin()[count - 1]; }
    void Clear() { count = 0; }

    bool Contains(const T& value) { return std::find(begin(), end(), value) != end(); }
    void Add(T value) {
        new (&begin()[count]) T(value);
        ++count;
    }
    void AddUnique(const T& value) {
        if (!Contains(value))
            Add(value);
    }
    void PushBack(const T& value) {
        new (&begin()[count]) T(value);
        ++count;
    }
    T PopBack() {
        T value(begin()[count - 1]);
        --count;
        return value;
    }
    void Resize(u32 size) {
        for (u32 i = count; i < size; ++i)
            new (&begin()[i]) T();
        count = size;
    }
    // The value at `index`; the array grows to hold it.
    T& At(u32 index) {
        u32 size = index + 1;
        if (size > count)
            Resize(size);
        return begin()[index];
    }

    u32 count;
    alignas(4) u8 storage[N * sizeof(T)];
};

using UnkRecords_lc66c60 = UnkInPlaceArray_lc66c60<UnkRecord_lc66c60, 300>;
using UnkPoints_lc66c60 = UnkInPlaceArray_lc66c60<UnkVec2_lc66c60, 300>;
using UnkFan_lc66c60 = UnkInPlaceArray_lc66c60<UnkVec2_lc66c60, 128>;

// Puts the record in place of the last one, unless another is the same.
inline void ReplaceLast(UnkRecords_lc66c60& records, const UnkRecord_lc66c60& record) {
    records.Resize(records.count - 1);
    records.AddUnique(record);
}

// ---- What the tree's query finds ----

// What a hit lies in; kind 4 is a box, kind 0x10 holds a pool of outlines.
struct UnkWorld_lc66c60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();

    UnkPool_0x48* Outlines() { return reinterpret_cast<UnkPool_0x48*>(outlines); }

    u8 pad_0x8[0xa0];
    u8 outlines[8];  // 0xa8
};

struct UnkCollider_lc66c60 {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
    u8 pad_0x28[0x130];
    UnkWorld_lc66c60* world;  // 0x158
};
static_assert(__builtin_offsetof(UnkCollider_lc66c60, world) == 0x158, "UnkCollider_lc66c60 layout");

struct UnkHitObject_lc66c60 : base::RefCounted {
    UnkCollider_lc66c60* collider;  // 0x10
};

struct UnkHitRef_lc66c60 {
    UnkHitObject_lc66c60* ptr;

    UnkHitRef_lc66c60() : ptr(nullptr) {}
    UnkHitRef_lc66c60(const UnkHitRef_lc66c60& o) : ptr(nullptr) {
        if (o.ptr)
            Set(o.ptr);
    }
    ~UnkHitRef_lc66c60() { Release(); }

    void Release() {
        if (UnkHitObject_lc66c60* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    void Set(UnkHitObject_lc66c60* p) {
        ++p->ref_count;
        Release();
        ptr = p;
    }
};

struct UnkContact_lc66c60 {
    UnkHitRef_lc66c60 object;
    UnkHitRef_lc66c60 field_0x8;
    s32 handle;     // 0x10
    Vector3 point;  // 0x14
    Vector3 field_0x20;
    Vector3 normal;  // 0x2c
    u32 field_0x38;
    u32 flags;  // 0x3c
    u32 field_0x40;

    UnkContact_lc66c60()
        : handle(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkContact_lc66c60(const UnkContact_lc66c60& o)
        : object(o.object), field_0x8(o.field_0x8), handle(o.handle), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), field_0x38(o.field_0x38), flags(o.flags), field_0x40(o.field_0x40) {}

    u32 Edge() const { return static_cast<u16>(handle); }
    UnkCollider_lc66c60* Collider() const { return object.ptr ? object.ptr->collider : nullptr; }
};
static_assert(sizeof(UnkContact_lc66c60) == 0x48, "UnkContact_lc66c60 layout");

// All the contacts of one query.
struct UnkContactList_lc66c60 {
    void** vtable;
    UnkInPlaceArray_lc66c60<UnkContact_lc66c60, 64> contacts;  // 0x8

    UnkContactList_lc66c60() { vtable = g_unk_7101a23c58 + 2; }
    ~UnkContactList_lc66c60() { vtable = g_unk_7101a23c58 + 2; }
};

// A vector as three words: passed in general registers, where three floats would go in vector ones.
struct UnkWords3_lc66c60 {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkContactQuery_lc66c60 : UnkContactList_lc66c60 {
    UnkWords3_lc66c60 origin;     // 0x120c
    UnkWords3_lc66c60 direction;  // 0x1218

    UnkContactQuery_lc66c60(UnkWords3_lc66c60 o, UnkWords3_lc66c60 d) {
        vtable = g_unk_7101a2e230 + 2;
        origin = o;
        direction = d;
    }
};
static_assert(__builtin_offsetof(UnkContactQuery_lc66c60, origin) == 0x120c, "UnkContactQuery_lc66c60 layout");

// A contact, and whether an outline was already cut there.
struct UnkNode_lc66c60 {
    UnkNode_lc66c60() : used(false) {}
    explicit UnkNode_lc66c60(const UnkContact_lc66c60& c) : contact(c), used(false) {}

    UnkContact_lc66c60 contact;
    bool used;  // 0x48
};
static_assert(sizeof(UnkNode_lc66c60) == 0x50, "UnkNode_lc66c60 layout");

struct UnkNodes_lc66c60 : UnkInPlaceArray_lc66c60<UnkNode_lc66c60, 64> {
    void AddContact(const UnkContact_lc66c60& contact) {
        new (&begin()[count]) UnkNode_lc66c60(contact);
        ++count;
    }
    void MarkUsed(u32 index) { At(index).used = true; }
};

// Every contact of the query is kept.
inline bool IsWanted(UnkContact_lc66c60 contact) {
    return true;
}

static inline UnkWorld_lc66c60* AsKind(UnkWorld_lc66c60* world, s32 kind) {
    return ((world != nullptr) & (world->GetKind() == kind)) ? world : nullptr;
}

// ---- The search ----

struct UnkShape_lc66c60 {
    void* vtable;
    u8 pad_0x8[0x90];
    bool field_0x98;
    u8 pad_0x99[0x87];

    UnkShape_lc66c60() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    UnkShape_lc66c60(const UnkShape_lc66c60& o) {
        CPolygonCollectionShape_CopyConstruct(reinterpret_cast<char*>(this), reinterpret_cast<const char*>(&o));
    }
    ~UnkShape_lc66c60() { fn_7100d62bd8(this); }
    UnkShape_lc66c60& operator=(const UnkShape_lc66c60& o) {
        fn_7100d62ca8(this, &o);
        return *this;
    }

    void Add(UnkOutline_lc66c60* outline) { fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(this), outline->Get()); }
};
static_assert(sizeof(UnkShape_lc66c60) == 0x120, "UnkShape_lc66c60 layout");

// The shapes handed to the colliders: a singly linked list that owns its nodes.
struct UnkShapeList_lc66c60 {
    struct Node {
        UnkShape_lc66c60 shape;
        Node* next;  // 0x120

        explicit Node(const UnkShape_lc66c60& s) : shape(s), next(nullptr) {}
    };

    char* vtable;
    u32 count;                    // 0x8
    Node* head;                   // 0x10
    Node* tail;                   // 0x18
    base::IAllocator* allocator;  // 0x20
    u32 flags;                    // 0x28

    UnkShapeList_lc66c60()
        : vtable(g_unk_7101aa4fb0 + 0x10), count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()),
          flags(0x13) {}
    ~UnkShapeList_lc66c60() {
        vtable = g_unk_7101aa4fb0 + 0x10;
        for (Node* node = head; node;) {
            Node* next = node->next;
            node->~Node();
            allocator->Free(node);
            node = next;
        }
    }

    // Adds a copy of the shape and returns the last shape of the list.
    UnkShape_lc66c60* PushBack(UnkShape_lc66c60 shape) {
        void* memory = allocator->Allocate(sizeof(Node), 8, flags);
        if (memory) {
            Node* node = new (memory) Node(shape);
            if (count == 0) {
                head = node;
                tail = node;
                count = 1;
            } else {
                tail->next = node;
                node->next = nullptr;
                tail = node;
                ++count;
            }
        }
        return &tail->shape;
    }
};
static_assert(sizeof(UnkShapeList_lc66c60) == 0x30, "UnkShapeList_lc66c60 layout");

struct UnkLists_lc66c60 {
    UnkRecords_lc66c60 open;
    UnkRecords_lc66c60 path;
};

struct UnkSearch_lc66c60 {
    UnkShapeList_lc66c60 shapes;  // 0x0
    UnkShape_lc66c60 area;        // 0x30
    UnkVec2_lc66c60 center;       // 0x150
    UnkVec2_lc66c60 axis_x;       // 0x158
    UnkVec2_lc66c60 axis_y;       // 0x160
    u32 mask;                     // 0x168
    f32 reach;                    // 0x16c
    void* tracker;                // 0x170
    UnkLists_lc66c60 lists;
    const UnkOutline_lc66c60* target;  // 0x5f40
    s32 max_steps;                     // 0x5f48

    UnkSearch_lc66c60() : mask(0), reach(0.0f), tracker(nullptr), target(nullptr) {}

    void Start(const UnkShape_lc66c60& shape, UnkVec2_lc66c60 origin, UnkVec2_lc66c60 x, UnkVec2_lc66c60 y, u32 layers,
               f32 distance, void* tree, const UnkOutline_lc66c60* cone, s32 steps) {
        area = shape;
        center = origin;
        axis_x = x;
        axis_y = y;
        mask = layers;
        reach = distance;
        tracker = tree;
        target = cone;
        max_steps = steps;
    }
};
static_assert(__builtin_offsetof(UnkSearch_lc66c60, max_steps) == 0x5f48, "UnkSearch_lc66c60 layout");

// Orders records by their angle to an axis around a centre.
struct UnkAngleOrder_lc66c60 {
    UnkVec2_lc66c60 center;
    UnkVec2_lc66c60 axis;

    UnkAngleOrder_lc66c60(UnkVec2_lc66c60 c, UnkVec2_lc66c60 a) : center(c), axis(a) {}
};

// ---- The unit's other functions ----

struct UnkNodeSearch_lc71c04;
struct UnkNodeList_lc71c04;
struct UnkRecordArray_lc71740;
struct UnkSideMover_lc70980;
struct UnkPolygon2D;

struct UnkNodeList_lc6e18c;
bool fn_7100c6e18c(UnkNoArg, UnkStruct_0x48* slot, u32 start, UnkNodeList_lc6e18c* nodes);
struct UnkScan_lc6e8c4;
struct UnkWorld_lc6e8c4;
struct UnkEdge_lc6e8c4;
struct UnkContact_lc6e8c4;
struct UnkVec2_lc6e8c4;
struct UnkNode_lc6e8c4;
struct UnkRecord_lc6e8c4;
template <class T, u32 N>
struct UnkInPlaceArray_lc6e8c4;
using UnkRecords_lc6e8c4 = UnkInPlaceArray_lc6e8c4<UnkRecord_lc6e8c4, 100>;
using UnkPoints_lc6e8c4 = UnkInPlaceArray_lc6e8c4<UnkVec2_lc6e8c4, 100>;
using UnkNodes_lc6e8c4 = UnkInPlaceArray_lc6e8c4<UnkNode_lc6e8c4, 16>;
bool fn_7100c6e8c4(const UnkScan_lc6e8c4* self, UnkWorld_lc6e8c4* world, const UnkEdge_lc6e8c4* segment,
                   const UnkContact_lc6e8c4* contact, bool forward, bool whole, UnkVec2_lc6e8c4 offset, u32 first_node,
                   bool increasing, UnkNodes_lc6e8c4* nodes, UnkRecords_lc6e8c4* records, UnkPoints_lc6e8c4* points);
// fn_7100c6e8c4 with the types of this file.
using UnkCollectArc_lc66c60 = bool (*)(const UnkSearch_lc66c60* self, UnkWorld_lc66c60* world,
                                       const UnkEdge_lc66c60* segment, const UnkContact_lc66c60* contact, bool forward,
                                       bool whole, UnkVec2_lc66c60 offset, u32 first_node, bool increasing,
                                       UnkNodes_lc66c60* nodes, UnkRecords_lc66c60* records, UnkPoints_lc66c60* points);
bool fn_7100c70980(UnkSideMover_lc70980* self, bool reversed, UnkPolygon2D* path, u32 index, f32 v, f32 a, f32 b, f32 c,
                   f32 d, f32 e, f32 f, f32 g, f32 h, f32 k, bool* out_a, bool* out_b);
bool fn_7100c713d4(UnkNodeSearch_lc75684* self, UnkNodeList_lc75684* list, const UnkNode_lc75684* given, s32* out);
// fn_7100c713d4 as this function calls it: with a copy of the record.
using UnkFindSame_lc66c60 = bool (*)(UnkSearch_lc66c60* self, const UnkRecords_lc66c60* list, UnkRecord_lc66c60 given,
                                     u32* out);
void fn_7100c71740(UnkRecordArray_lc71740* dst, const UnkRecordArray_lc71740* src);
struct UnkTargetList_lc71894;
bool fn_7100c71894(UnkNoArg, const UnkSegment2D* edge, UnkNoArg, u32 start, UnkTargetList_lc71894* list, u32* out);
// The original's unit defines it, so the compiler knows it doesn't keep `out`; noescape says so here.
void fn_7100c71c04(UnkNodeSearch_lc71c04* self, UnkNodeList_lc71c04* nodes, u32 index,
                   UnkNodeList_lc71c04* __attribute__((noescape)) out);
bool fn_7100c71edc(UnkNodeSearch_lc75684* self);
struct UnkUnit2177;
void fn_7100c72140(UnkUnit2177* self, void* tracker);
// Sorts the records (std::sort with the order above).
void fn_7100c75e40(UnkRecord_lc66c60* first, UnkRecord_lc66c60* last, const UnkAngleOrder_lc66c60& order);
struct UnkCollider188;
void fn_7100c77bcc(base::global::CRntVector<UnkCollider188>* self, u32 n);

inline void SortRecords(UnkRecord_lc66c60* first, UnkRecord_lc66c60* last, UnkAngleOrder_lc66c60 order) {
    fn_7100c75e40(first, last, order);
}

inline void SortByAngle(UnkRecords_lc66c60& records, UnkVec2_lc66c60 center, UnkVec2_lc66c60 axis) {
    UnkAngleOrder_lc66c60 order(center, axis);
    SortRecords(records.begin(), records.end(), order);
}

// Ends both lists of points at the node, which is used up.
inline void TakeNode(UnkNodes_lc66c60& nodes, u32 index, UnkPoints_lc66c60& passed, UnkPoints_lc66c60& ordered) {
    Vector3& point = nodes.At(index).contact.point;
    UnkVec2_lc66c60 p(point.x, point.y);
    passed.Add(p);
    ordered.Add(p);
    nodes.At(index).used = true;
}

// Whether the id is the string's.
static inline bool IsNamed(const CStrId& id, const CRntString& text) {
    ++id.data->reads;
    return id.data->string.key == text.key;
}

static inline bool NameContains(const CStrId& id, const char* text) {
    ++id.data->reads;
    return id.data != &g_string_pool->empty && CRntString_Contains(&id.data->string, text);
}

inline Vector3 Translation(const Matrix44& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

// ---- The colliders of the cut outlines ----

struct UnkConeCollider_lc66c60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(bool on);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(bool on);

    u8 pad_0x8[0x8];
    void* field_0x10;
    s64 name_key;  // 0x18
    CStrId name;   // 0x20
    u8 pad_0x28[0x160];
};
static_assert(sizeof(UnkConeCollider_lc66c60) == 0x188, "UnkConeCollider_lc66c60 layout");

// Adds a collider with the given name to the unit's array.
static inline UnkConeCollider_lc66c60* AddCollider(CStrId name) {
    auto& colliders = reinterpret_cast<base::global::CRntVector<UnkConeCollider_lc66c60>&>(g_unk_7172791e48);
    fn_7100c77bcc(reinterpret_cast<base::global::CRntVector<UnkCollider188>*>(&colliders), colliders.count + 1);
    u32 count = colliders.count;
    UnkConeCollider_lc66c60* end = &colliders.data[count];
    UnkConeCollider_lc66c60* collider = count ? &end[-1] : end;
    collider->field_0x10 = nullptr;
    collider->name = name;
    collider->name_key = name.data->string.key;
    return collider;
}

// ---- The two casts that end the search ----

struct UnkCastHit_lc66c60 {
    s32 id;
    Vector3 point;
    Vector3 field_0x10;
    Vector3 normal;
    u32 field_0x28;
    u32 flags;

    UnkCastHit_lc66c60()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

// The nearest hit from the origin, when one is found.
struct UnkCastQuery_lc66c60 {
    void** vtable;
    UnkCastHit_lc66c60 hit;
    bool found;  // 0x38
    u32 field_0x3c;
    Vector3 origin;  // 0x40
    u64 field_0x50;

    explicit UnkCastQuery_lc66c60(Vector3 from) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        origin = from;
        field_0x50 = 0;
    }
};
static_assert(__builtin_offsetof(UnkCastQuery_lc66c60, origin) == 0x40, "UnkCastQuery_lc66c60 layout");

struct UnkCast_lc66c60 {
    UnkVec2_lc66c60 start;
    UnkVec2_lc66c60 end;
    UnkVec2_lc66c60 delta;

    UnkCast_lc66c60(const UnkVec2_lc66c60& s, const UnkVec2_lc66c60& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline UnkManager_7100863a8c* CollisionManager() {
    UnkManager_7100863a8c* manager = g_unk_71726a4788;
    if (!manager) {
        manager = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(manager);
        g_unk_71726a4788 = manager;
    }
    return manager;
}

static inline Matrix44 Identity() {
    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

// 200 units along the vector.
inline UnkVec2_lc66c60 Step(Vector3 v) {
    f32 inverse = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inverse;
    v.y *= inverse;
    return UnkVec2_lc66c60(v.x * 200.0f, v.y * 200.0f);
}

static inline void CastAt(UnkShape_lc66c60* shape, const UnkCast_lc66c60& cast, UnkCastQuery_lc66c60* query) {
    fn_7100d56604(reinterpret_cast<UnkWorld*>(Tester()), reinterpret_cast<const UnkQueryBox*>(&cast),
                  reinterpret_cast<UnkShape_7100d56604*>(shape),
                  reinterpret_cast<const UnkMtx34*>(&static_cast<const Matrix44&>(Identity())), query, 2);
}

void fn_7100c66c60(const Vector3* center, const Vector3* axis_x, const Vector3* axis_y, u32 mask, f32 start_angle,
                   f32 step, f32 radius, f32 offset_y, UnkTileOutlines* out, u32 rays) {
    UnkContactQuery_lc66c60 query(reinterpret_cast<const UnkWords3_lc66c60&>(*center),
                                  reinterpret_cast<const UnkWords3_lc66c60&>(*axis_x));
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);

    // The cone: its centre, then the points of the fan.
    UnkOutline_lc66c60 cone;
    UnkVec2_lc66c60 origin(center->x, center->y + offset_y);
    cone.Add(origin);
    UnkFan_lc66c60 fan;
    UnkVec2_lc66c60 fan_first;
    UnkVec2_lc66c60 fan_last;
    for (u32 i = 0; i <= rays; ++i) {
        f32 angle = start_angle - i * step;
        f32 x = center->x + sinf(angle) * radius;
        f32 y = center->y + cosf(angle) * radius;
        fan_last = UnkVec2_lc66c60(x, y);
        fan.Add(fan_last);
        if (i == 0)
            fan_first = fan_last;
        cone.Add(fan_last);
    }
    cone.Close();
    f32 reach = Length(UnkVec2_lc66c60(origin.x - fan_first.x, origin.y - fan_first.y));

    UnkShape_lc66c60 shape;
    shape.Add(&cone);
    shape.field_0x98 = true;
    if (QueryCollisionTreeForTransformedShapeOverlaps(
            tree, mask, reinterpret_cast<UnkShape*>(&shape),
            reinterpret_cast<const UnkMtx44*>(&static_cast<const Matrix44&>(Identity())), &query, 0)) {
        void* tracker =
            fn_7100d475ec(reinterpret_cast<UnkStruct_71007e44b8*>(CollisionManager()), &g_unk_7172791e88, 0x200);
        UnkShape_lc66c60 spare;
        UnkSearch_lc66c60 search;
        search.Start(shape, origin, UnkVec2_lc66c60(*axis_x), UnkVec2_lc66c60(*axis_y), mask, reach, tracker, &cone,
                     1000);

        UnkRecords_lc66c60 all;
        UnkRecords_lc66c60 records;
        UnkPoints_lc66c60 points;
        UnkOutlineList_lc66c60 outlines;

        if (query.contacts.count != 0) {
            UnkNodes_lc66c60 nodes;
            for (UnkContact_lc66c60* it = query.contacts.begin(); it != query.contacts.end(); ++it) {
                UnkContact_lc66c60 contact(*it);
                if (IsWanted(contact))
                    nodes.AddContact(contact);
            }

            all.Clear();
            records.Clear();
            UnkVec2_lc66c60 to_first(DirectionTo(origin, fan_first));
            f32 first = RoundCosine(Dot(to_first, UnkVec2_lc66c60(*axis_x)));
            search.lists.open.Add(UnkRecord_lc66c60(origin, 1, first, &cone, 0));
            UnkVec2_lc66c60 to_last(DirectionTo(origin, fan_last));
            f32 last = RoundCosine(Dot(to_last, UnkVec2_lc66c60(*axis_x)));

            u32 i = 0;
            for (UnkNode_lc66c60* it = nodes.begin(); it != nodes.end(); ++it) {
                UnkNode_lc66c60 node(*it);
                if (node.used) {
                    ++i;
                    continue;
                }
                UnkContact_lc66c60 hit(node.contact);
                if (IsNamed(hit.Collider()->name, CRntString("collision_husk")) ||
                    NameContains(hit.object.ptr->collider->name, "collision_light_") ||
                    IsNamed(hit.Collider()->name, CRntString("Collision"))) {
                    ++i;
                    continue;
                }
                UnkVec2_lc66c60 pos(hit.point.x, hit.point.y);
                UnkVec2_lc66c60 offset(Translation(fn_7100d36a2c(reinterpret_cast<UnkShape*>(hit.Collider()))));

                if (hit.flags & 1) {
                    UnkWorld_lc66c60* found = hit.object.ptr->collider->world;
                    if (UnkWorld_lc66c60* world = AsKind(found, 0x10)) {
                        // An outline of a pool.
                        if (fn_7100c6e18c(UnkNoArg(), ResolveHandleToPoolSlot(world->Outlines(), hit.handle), i,
                                          reinterpret_cast<UnkNodeList_lc6e18c*>(&nodes))) {
                            ++i;
                            continue;
                        }
                        UnkSegment2D segment =
                            fn_710012436c(reinterpret_cast<UnkPolygonCollection2D*>(world->Outlines()), hit.handle);
                        UnkEdge_lc66c60& edge = reinterpret_cast<UnkEdge_lc66c60&>(segment);
                        edge.start.x = offset.x + edge.start.x;
                        edge.start.y = offset.y + edge.start.y;
                        edge.end.x = offset.x + edge.end.x;
                        edge.end.y = offset.y + edge.end.y;

                        if (!(hit.flags & 0x20)) {
                            // The cone holds the whole outline.
                            records.Clear();
                            points.Clear();
                            reinterpret_cast<UnkCollectArc_lc66c60>(fn_7100c6e8c4)(
                                &search, world, &edge, &hit, true, true, offset, i, false, &nodes, &records, &points);
                            SortByAngle(records, origin, UnkVec2_lc66c60(*axis_x));
                            UnkOutline_lc66c60 outline;
                            u32 index = 0;
                            for (UnkVec2_lc66c60 p : points) {
                                outline.Add(p);
                                for (UnkRecord_lc66c60& record : records) {
                                    if (IsNear(record.pos, p, 0.1f)) {
                                        record.edge = index;
                                        break;
                                    }
                                }
                                ++index;
                            }
                            outline.Close();
                            if (outline.EdgeCount() != 0)
                                outlines.PushBack(outline);
                            for (UnkRecord_lc66c60 record : records) {
                                if (!all.Contains(record)) {
                                    // Moves every edge of the outline by the offset; nothing is kept.
                                    u32 count = record.outline->EdgeCount();
                                    for (u32 k = 0; k < count; ++k) {
                                        UnkEdge_lc66c60 moved = record.outline->Edge(k);
                                        moved.start.x = offset.x + moved.start.x;
                                        moved.start.y = offset.y + moved.start.y;
                                        moved.end.x = offset.x + moved.end.x;
                                        moved.end.y = offset.y + moved.end.y;
                                    }
                                    all.Add(UnkRecord_lc66c60(record.pos, 0, record.angle, outlines.Last(), record.edge,
                                                              offset));
                                }
                            }
                        } else {
                            // The cone's side cuts the outline.
                            f32 cosine = Dot(DirectionTo(origin, pos), UnkVec2_lc66c60(*axis_x));
                            f32 angle = RoundCosine(cosine);
                            u32 handle = hit.handle;
                            auto* slot = reinterpret_cast<UnkOutline_lc66c60*>(
                                ResolveHandleToPoolSlot(world->Outlines(), handle));
                            u32 index = hit.Edge();
                            UnkEdge_lc66c60 next(edge);
                            if (IsNear(pos, next.End(), 0.01f))
                                next = slot->EdgeAfter(index);
                            UnkVec2_lc66c60 next_end(next.End());
                            UnkVec2_lc66c60 to_next = DirectionTo(origin, next_end);
                            f32 next_angle = RoundCosine(Dot(to_next, UnkVec2_lc66c60(*axis_x)));
                            UnkEdge_lc66c60 previous(edge);
                            if (IsNear(pos, previous.Start(), 0.01f))
                                previous = slot->EdgeBefore(index);
                            UnkVec2_lc66c60 previous_start(previous.Start());
                            UnkVec2_lc66c60 to_previous = DirectionTo(origin, previous_start);
                            f32 previous_angle = RoundCosine(Dot(to_previous, UnkVec2_lc66c60(*axis_x)));

                            f32 pos_distance = DistSq(origin, pos);
                            f32 next_distance = DistSq(origin, next_end);
                            f32 previous_distance = DistSq(origin, previous_start);
                            f32 next_side = RoundCosine(Dot(to_next, UnkVec2_lc66c60(*axis_y)));
                            f32 previous_side = RoundCosine(Dot(to_previous, UnkVec2_lc66c60(*axis_y)));
                            if (IsNear(next_angle, angle, 0.000001f) && IsStraight(angle))
                                next_side = 0.0f;
                            if (IsNear(previous_angle, angle, 0.000001f) && IsStraight(angle))
                                previous_side = 0.0f;
                            bool side_a = false;
                            bool side_b = false;
                            if (!fn_7100c70980(reinterpret_cast<UnkSideMover_lc70980*>(&search), cosine <= 0.0f,
                                               reinterpret_cast<UnkPolygon2D*>(slot), index, angle, last, first,
                                               next_angle, previous_angle, next_side, previous_side, next_distance,
                                               previous_distance, pos_distance, &side_a, &side_b)) {
                                nodes.MarkUsed(i);
                                ++i;
                                continue;
                            }
                            if (side_a) {
                                records.Clear();
                                points.Clear();
                                points.Add(pos);
                                if (!reinterpret_cast<UnkCollectArc_lc66c60>(fn_7100c6e8c4)(
                                        &search, world, &edge, &hit, true, false, offset, i, cosine <= 0.0f, &nodes,
                                        &records, &points)) {
                                    nodes.MarkUsed(i);
                                    ++i;
                                    continue;
                                }
                                UnkOutline_lc66c60 outline;
                                u32 count = points.count;
                                for (u32 k = 0; k < count; ++k)
                                    outline.Add(points.At(k));
                                if (records.count != 0 && IsNear(pos.x, records.Last().pos.x, 0.01f) &&
                                    IsNear(pos.y, records.Last().pos.y, 0.01f))
                                    outline.Close();
                                if (outline.EdgeCount() != 0)
                                    outlines.PushBack(outline);
                                all.AddUnique(UnkRecord_lc66c60(pos, 0, angle, outlines.Last(), 0));
                                u32 k = 0;
                                for (UnkRecord_lc66c60 record : records)
                                    all.Add(
                                        UnkRecord_lc66c60(record.pos, record.side, record.angle, outlines.Last(), ++k));
                            } else if (side_b) {
                                records.Clear();
                                points.Clear();
                                if (!reinterpret_cast<UnkCollectArc_lc66c60>(fn_7100c6e8c4)(
                                        &search, world, &edge, &hit, false, false, offset, i, cosine <= 0.0f, &nodes,
                                        &records, &points)) {
                                    nodes.MarkUsed(i);
                                    ++i;
                                    continue;
                                }
                                points.AddUnique(pos);
                                UnkOutline_lc66c60 outline;
                                u32 count = points.count;
                                for (u32 k = 0; k < count; ++k)
                                    outline.Add(points.At(k));
                                if (records.count != 0 && IsNear(pos.x, records.Last().pos.x, 0.01f) &&
                                    IsNear(pos.y, records.Last().pos.y, 0.01f))
                                    outline.Close();
                                if (outline.EdgeCount() != 0)
                                    outlines.PushBack(outline);
                                records.AddUnique(
                                    UnkRecord_lc66c60(pos, 0, angle, outlines.Last(), static_cast<u16>(handle)));
                                if (records.count != 0) {
                                    u32 same = 0;
                                    UnkRecord_lc66c60 head = records.begin()[0];
                                    if (reinterpret_cast<UnkFindSame_lc66c60>(fn_7100c713d4)(&search, &all, head, &same)) {
                                        // The outline goes on where an earlier one ends: joins the two.
                                        const UnkOutline_lc66c60* joined = all.At(same).outline;
                                        UnkRecords_lc66c60 inside;
                                        UnkRecords_lc66c60 outside;
                                        for (UnkRecord_lc66c60 record : all) {
                                            if (IsInside(record.outline, joined))
                                                inside.Add(record);
                                            else
                                                outside.Add(record);
                                        }
                                        fn_7100c71740(reinterpret_cast<UnkRecordArray_lc71740*>(&all),
                                                      reinterpret_cast<const UnkRecordArray_lc71740*>(&outside));
                                        outside.Clear();
                                        outlines.PopBack();
                                        UnkOutlineList_lc66c60::Iterator it = outlines.Begin();
                                        while (!it.IsEnd()) {
                                            UnkOutline_lc66c60 copy(it.node->outline);
                                            if (IsInside(&copy, joined)) {
                                                outlines.Remove(it.node);
                                                break;
                                            }
                                            it.Next();
                                        }
                                        UnkOutline_lc66c60 whole;
                                        inside.Resize(inside.count - 1);
                                        for (UnkRecord_lc66c60& record : inside)
                                            whole.Add(record.pos);
                                        for (UnkRecord_lc66c60& record : records)
                                            whole.Add(record.pos);
                                        outlines.PushBack(whole);
                                        u32 k = 0;
                                        for (UnkRecord_lc66c60 record : inside) {
                                            all.Add(UnkRecord_lc66c60(record.pos, record.side, record.angle,
                                                                      outlines.Last(), k));
                                            ++k;
                                        }
                                        for (UnkRecord_lc66c60 record : records)
                                            all.Add(UnkRecord_lc66c60(record.pos, record.side, record.angle,
                                                                      outlines.Last(), k++));
                                    } else {
                                        u32 k = 0;
                                        for (UnkRecord_lc66c60 record : records)
                                            all.Add(UnkRecord_lc66c60(record.pos, record.side, record.angle,
                                                                      outlines.Last(), k++));
                                    }
                                }
                            }
                        }
                    } else {
                        UnkWorld_lc66c60* other = hit.object.ptr->collider->world;
                        if (AsKind(other, 4)) {
                            // A box.
                            UnkVec2_lc66c60 to_pos = DirectionTo(origin, pos);
                            f32 cosine = Dot(to_pos, UnkVec2_lc66c60(*axis_x));
                            pos = UnkVec2_lc66c60(hit.point.x, hit.point.y);
                            auto* box = reinterpret_cast<const UnkBoxShape_d52bd0*>(other);
                            Vector3 place = Translation(fn_7100d36a2c(reinterpret_cast<UnkShape*>(hit.Collider())));
                            f32 x = place.x;
                            f32 y = place.y;
                            UnkVec2_lc66c60 corner_a(x - fn_7100d5e52c(box).x, y + fn_7100d5e52c(box).y);
                            UnkVec2_lc66c60 corner_d(x - fn_7100d5e52c(box).x, y - fn_7100d5e52c(box).y);
                            UnkVec2_lc66c60 corner_c(x + fn_7100d5e52c(box).x, y - fn_7100d5e52c(box).y);
                            UnkVec2_lc66c60 corner_b(x + fn_7100d5e52c(box).x, y + fn_7100d5e52c(box).y);
                            UnkOutline_lc66c60 outline;
                            outline.Add(corner_a);
                            outline.Add(corner_b);
                            outline.Add(corner_c);
                            outline.Add(corner_d);
                            outline.Close();
                            if (outline.EdgeCount() != 0) {
                                outlines.PushBack(outline);
                                u32 index = 0;
                                bool is_entire = true;
                                if (!IsNear(pos, corner_a, 1.0f) && !IsNear(pos, corner_d, 1.0f) &&
                                    !IsNear(pos, corner_c, 1.0f) && !IsNear(pos, corner_b, 1.0f)) {
                                    UnkEdge_lc66c60 top(corner_a, corner_b);
                                    UnkEdge_lc66c60 right(corner_b, corner_c);
                                    UnkEdge_lc66c60 bottom(corner_c, corner_d);
                                    UnkEdge_lc66c60 left(corner_d, corner_a);
                                    UnkEdge_lc66c60 side;
                                    if (top.Touches(pos)) {
                                        index = 0;
                                        side = top;
                                    } else if (right.Touches(pos)) {
                                        index = 1;
                                        side = right;
                                    } else if (bottom.Touches(pos)) {
                                        index = 2;
                                        side = bottom;
                                    } else if (left.Touches(pos)) {
                                        index = 3;
                                        side = left;
                                    }
                                    const UnkVec2_lc66c60 from(side.Start());
                                    UnkEdge_lc66c60 moved(side);
                                    moved.start.x += offset.x;
                                    moved.start.y += offset.y;
                                    moved.end.x += offset.x;
                                    moved.end.y += offset.y;
                                    bool side_a = false;
                                    bool side_b = false;
                                    f32 angle = RoundCosine(cosine);
                                    UnkEdge_lc66c60 next(moved);
                                    if (IsNear(pos, next.End(), 0.01f))
                                        next = outline.EdgeAfter(index);
                                    UnkVec2_lc66c60 next_end(next.End());
                                    UnkVec2_lc66c60 to_next = DirectionTo(origin, next_end);
                                    f32 next_angle = RoundCosine(Dot(to_next, UnkVec2_lc66c60(*axis_x)));
                                    UnkEdge_lc66c60 previous(moved);
                                    if (IsNear(pos, previous.Start(), 0.01f))
                                        previous = outline.EdgeBefore(index);
                                    UnkVec2_lc66c60 previous_start(previous.Start());
                                    UnkVec2_lc66c60 to_previous = DirectionTo(origin, previous_start);
                                    f32 previous_angle = RoundCosine(Dot(to_previous, UnkVec2_lc66c60(*axis_x)));

                                    f32 pos_distance = DistSq(origin, pos);
                                    f32 next_distance = DistSq(origin, next_end);
                                    f32 previous_distance = DistSq(origin, previous_start);
                                    f32 next_side = RoundCosine(Dot(to_next, UnkVec2_lc66c60(*axis_y)));
                                    f32 previous_side = RoundCosine(Dot(to_previous, UnkVec2_lc66c60(*axis_y)));
                                    if (IsNear(next_angle, angle, 0.000001f) && IsStraight(angle))
                                        next_side = 0.0f;
                                    if (IsNear(previous_angle, angle, 0.000001f) && IsStraight(angle))
                                        previous_side = 0.0f;
                                    fn_7100c70980(reinterpret_cast<UnkSideMover_lc70980*>(&search), cosine <= 0.0f,
                                                  reinterpret_cast<UnkPolygon2D*>(&outline), index, angle, last, first,
                                                  next_angle, previous_angle, next_side, previous_side, next_distance,
                                                  previous_distance, pos_distance, &side_a, &side_b);

                                    UnkOutline_lc66c60 walked;
                                    UnkOutline_lc66c60 whole(*outlines.Last());
                                    UnkPoints_lc66c60 passed;
                                    UnkPoints_lc66c60 ordered;
                                    u32 at = index;
                                    if (side_a) {
                                        passed.Add(pos);
                                        ordered.Add(pos);
                                        u32 end = 0;
                                        if (fn_7100c71894(UnkNoArg(), &side, UnkNoArg(), i,
                               reinterpret_cast<UnkTargetList_lc71894*>(&nodes), &end)) {
                                            TakeNode(nodes, end, passed, ordered);
                                            is_entire = false;
                                        } else {
                                            do {
                                                passed.PushBack(side.End());
                                                ordered.PushBack(side.End());
                                                at = whole.NextEdge(at);
                                                side = whole.Edge(at);
                                                end = 0;
                                                if (fn_7100c71894(UnkNoArg(), &side, UnkNoArg(), i,
                               reinterpret_cast<UnkTargetList_lc71894*>(&nodes), &end)) {
                                                    TakeNode(nodes, end, passed, ordered);
                                                    is_entire = false;
                                                    break;
                                                }
                                            } while (side.Start() != from);
                                        }
                                    } else if (side_b) {
                                        passed.Add(pos);
                                        ordered.Add(pos);
                                        u32 end = 0;
                                        if (fn_7100c71894(UnkNoArg(), &side, UnkNoArg(), i,
                               reinterpret_cast<UnkTargetList_lc71894*>(&nodes), &end)) {
                                            TakeNode(nodes, end, passed, ordered);
                                            is_entire = false;
                                        } else {
                                            do {
                                                passed.PushBack(side.Start());
                                                ordered.PushBack(side.Start());
                                                at = whole.PreviousEdge(at);
                                                side = whole.Edge(at);
                                                if (fn_7100c71894(UnkNoArg(), &side, UnkNoArg(), i,
                               reinterpret_cast<UnkTargetList_lc71894*>(&nodes), &end)) {
                                                    TakeNode(nodes, end, passed, ordered);
                                                    is_entire = false;
                                                    break;
                                                }
                                            } while (side.Start() != from);
                                        }
                                    }
                                    if (!is_entire) {
                                        if (cosine <= 0.0f) {
                                            for (UnkVec2_lc66c60 p : ordered)
                                                walked.Add(p);
                                        } else {
                                            while (ordered.count != 0)
                                                walked.Add(ordered.PopBack());
                                        }
                                        outlines.PopBack();
                                        outlines.PushBack(walked);
                                        u32 k = 0;
                                        if (cosine <= 0.0f) {
                                            for (UnkVec2_lc66c60 p : passed) {
                                                f32 angle =
                                                    RoundCosine(Dot(DirectionTo(origin, p), UnkVec2_lc66c60(*axis_x)));
                                                all.AddUnique(UnkRecord_lc66c60(p, 0, angle, outlines.Last(), k));
                                                ++k;
                                            }
                                        } else {
                                            while (passed.count != 0) {
                                                UnkVec2_lc66c60 p(passed.PopBack());
                                                f32 angle =
                                                    RoundCosine(Dot(DirectionTo(origin, p), UnkVec2_lc66c60(*axis_x)));
                                                all.AddUnique(UnkRecord_lc66c60(p, 0, angle, outlines.Last(), k));
                                                ++k;
                                            }
                                        }
                                    }
                                }
                                if (is_entire) {
                                    // The box is not cut: adds the contact and the corners inside the cone.
                                    all.AddUnique(UnkRecord_lc66c60(pos, 0, cosine, outlines.Last(), index));

                                    f32 angle =
                                        RoundCosine(Dot(DirectionTo(origin, corner_a), UnkVec2_lc66c60(*axis_x)));
                                    f32 distance = DistSq(UnkVec2_lc66c60(*center), corner_a);
                                    if (distance <= radius * radius && angle <= last && angle >= first)
                                        all.AddUnique(UnkRecord_lc66c60(corner_a, 0, angle, outlines.Last(), 0));
                                    angle = RoundCosine(Dot(DirectionTo(origin, corner_b), UnkVec2_lc66c60(*axis_x)));
                                    distance = DistSq(UnkVec2_lc66c60(*center), corner_b);
                                    if (distance <= radius * radius && angle <= last && angle >= first)
                                        all.AddUnique(UnkRecord_lc66c60(corner_b, 0, angle, outlines.Last(), 1));
                                    angle = RoundCosine(Dot(DirectionTo(origin, corner_c), UnkVec2_lc66c60(*axis_x)));
                                    distance = DistSq(UnkVec2_lc66c60(*center), corner_c);
                                    if (distance <= radius * radius && angle <= last && angle >= first)
                                        all.AddUnique(UnkRecord_lc66c60(corner_c, 0, angle, outlines.Last(), 2));
                                    angle = Dot(DirectionTo(origin, corner_d), UnkVec2_lc66c60(*axis_x));
                                    distance = DistSq(UnkVec2_lc66c60(*center), corner_d);
                                    if (distance <= radius * radius && angle <= last && angle >= first)
                                        all.AddUnique(UnkRecord_lc66c60(corner_d, 0, angle, outlines.Last(), 3));
                                }
                            }
                        }
                    }
                }
                nodes.MarkUsed(i);
                ++i;
            }

            outlines.PushBack(cone);
            for (u32 k = 0, made = 0; k < outlines.count; ++k) {
                const UnkOutline_lc66c60* outline = outlines.At(k);
                if (outline->EdgeCount() == 1) {
                    UnkEdge_lc66c60 edge = outline->Edge(0);
                    if (IsNear(edge.Start(), edge.End(), 0.00001f))
                        continue;
                }
                char text[0x100];
                sprintf(text, "ConeCollisionCollider_%i", made);
                CStrId name(text, true);
                UnkConeCollider_lc66c60* collider = AddCollider(name);
                collider->vf_0x30(true);
                collider->vf_0x60(true);
                fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
                UnkShape_lc66c60 area;
                area.Add(outlines.At(k));
                UnkShape_lc66c60* added = search.shapes.PushBack(area);
                fn_7100d36d30(reinterpret_cast<UnkTriggerCollider_b0058*>(collider), added);
                fn_7100d59994(static_cast<UnkTracker_71008618cc*>(tracker),
                              reinterpret_cast<base::reflection::ReflectedObject*>(collider));
                ++made;
            }

            u32 ray = 1;
            for (UnkVec2_lc66c60 p : fan) {
                f32 angle = RoundCosineCoarse(Dot(DirectionTo(origin, p), UnkVec2_lc66c60(*axis_x)));
                all.AddUnique(UnkRecord_lc66c60(p, 1, angle, &cone, ray++));
            }

            SortByAngle(all, origin, UnkVec2_lc66c60(*axis_x));
            u32 total = all.count;
            UnkRecords_lc66c60 ordered;
            UnkRecords_lc66c60 cluster;
            u32 k = 0;
            while (k < total) {
                cluster.Clear();
                fn_7100c71c04(reinterpret_cast<UnkNodeSearch_lc71c04*>(&search),
                              reinterpret_cast<UnkNodeList_lc71c04*>(&all), k,
                              reinterpret_cast<UnkNodeList_lc71c04*>(&cluster));
                if (cluster.count == 1) {
                    ordered.Add(all.At(k));
                    ++k;
                } else {
                    // Of the records at one place, keeps the one whose edge leads nearest to the centre.
                    u32 best = 0;
                    f32 best_distance = -1.0f;
                    u32 n = cluster.count;
                    for (u32 j = 0; j < n; ++j) {
                        if (IsInside(cluster.At(j).outline, &cone))
                            continue;
                        UnkEdge_lc66c60 edge;
                        u32 edges = cluster.At(j).outline->EdgeCount();
                        if (cluster.At(j).edge == edges)
                            edge = cluster.At(j).outline->Edge(cluster.At(j).edge - 1);
                        else
                            edge = cluster.At(j).outline->Edge(cluster.At(j).edge);
                        const UnkVec2_lc66c60& p = cluster.At(j).pos;
                        UnkVec2_lc66c60 direction = Direction(edge);
                        UnkVec2_lc66c60 step(direction.x * 50.0f, direction.y * 50.0f);
                        f32 dx = step.x + p.x - origin.x;
                        f32 dy = step.y + p.y - origin.y;
                        f32 distance = dx * dx + dy * dy;
                        if (best_distance > distance || IsNear(best_distance, -1.0f, 0.001f)) {
                            best_distance = distance;
                            best = j;
                        }
                    }
                    ordered.Add(cluster.At(best));
                    k += cluster.count;
                }
            }
            for (UnkRecord_lc66c60 record : ordered)
                search.lists.open.Add(record);
            search.lists.open.Add(UnkRecord_lc66c60(origin, 1, last, &cone, 0));

            if (search.lists.open.count != 0) {
                if (search.lists.open.count == 2 && IsNear(search.lists.open.begin()[0].pos, origin, 1.0f) &&
                    IsNear(search.lists.open.begin()[1].pos, origin, 1.0f)) {
                    // Nothing is in the way: the cone itself.
                    *reinterpret_cast<UnkShape_lc66c60*>(out) = shape;
                    return;
                }
                if (!fn_7100c71edc(reinterpret_cast<UnkNodeSearch_lc75684*>(&search)))
                    return;
            }
            // Starts and ends the path where the cone's middle line meets it.
            UnkVec2_lc66c60 back = Step(*axis_x);
            UnkVec2_lc66c60 from(center->x, center->y);
            UnkCast_lc66c60 cast(from, UnkVec2_lc66c60(from.x - back.x, from.y - back.y));
            UnkCastQuery_lc66c60 back_query(*center);
            CastAt(&shape, cast, &back_query);
            if (back_query.found) {
                search.lists.path.At(0) = UnkRecord_lc66c60(UnkVec2_lc66c60(back_query.hit.point), 1, first, &cone, 0);
                UnkVec2_lc66c60 ahead = Step(*axis_x);
                UnkVec2_lc66c60 base(center->x, center->y);
                UnkCast_lc66c60 ahead_cast(base, UnkVec2_lc66c60(base.x + ahead.x, base.y + ahead.y));
                UnkCastQuery_lc66c60 ahead_query(*center);
                CastAt(&shape, ahead_cast, &ahead_query);
                if (ahead_query.found) {
                    ReplaceLast(search.lists.path,
                                UnkRecord_lc66c60(UnkVec2_lc66c60(ahead_query.hit.point), 1, last, &cone, 0));
                }
            }

            UnkOutline_lc66c60 result;
            for (UnkRecord_lc66c60* it = search.lists.path.begin(); it != search.lists.path.end(); ++it) {
                struct {
                    UnkVec2_lc66c60 pos;
                    u32 side;
                } point = {it->pos, it->side};
                fn_7100118b94(&result, reinterpret_cast<UnkVec3_71003e6530*>(&point));
            }
            result.Close();
            auto* out_shape = reinterpret_cast<UnkShape_lc66c60*>(out);
            out_shape->Add(&result);
            out_shape->field_0x98 = true;
        }
        fn_7100c72140(reinterpret_cast<UnkUnit2177*>(&search), tracker);
    }
}
