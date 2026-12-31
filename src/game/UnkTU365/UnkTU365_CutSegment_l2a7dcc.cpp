// Unit 365 ("navmesh::CNavMeshGenerator"): takes a segment into the list of open ones. One that overlaps
// or crosses an open segment removes it, and the parts of both are reported instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>
#include <utility>
#include "base/UnkVtableList.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU365.h"
#include "game/UnkTU57.h"
#include "game/malloc.h"
#include "types.h"

// The unit's copy of libc++'s std::__throw_bad_function_call. UnkTU365_Report_l2a9170.cpp defines it, through
// <functional>; this file only calls it, so it is declared outside std, where <functional> would define it again.
namespace unit365 {
[[noreturn]] void __throw_bad_function_call() asm("fn_71002a7bf0");
}  // namespace unit365

using base::global::CRntString;
using base::math::CVector2D;

extern const f32 g_unk_7101648c88;  // the size of a grid cell
extern void* g_unk_7101a21050[];

struct UnkEntry;
struct UnkVec4fE;
void fn_7100126550(const UnkSegment2D* seg1, const UnkSegment2D* seg2, f32* dist, f32* s, f32* t,
                   CVector2D* closest1, CVector2D* closest2);
struct UnkReporter_2a9170;
void fn_71002a9170(UnkReporter_2a9170* self, const UnkSegment2D* seg, bool flip, const CVector2D* dir, bool add,
                   f32 cross);
struct UnkProjection_ovb0229;
struct UnkPoint_ovb0229;
void fn_71002a8f58(UnkProjection_ovb0229* self, const UnkPoint_ovb0229* point, s32 id);

// A list entry: a segment (its length not yet computed) and the next entry.
struct UnkSegNode_l2a7dcc {
    CVector2D start;
    CVector2D end;
    f32 length;
    UnkSegNode_l2a7dcc* next;  // 0x18

    UnkSegNode_l2a7dcc(const UnkSegment2D& seg)
        : start{seg.start.x, seg.start.y}, end{seg.end.x, seg.end.y}, length(-1.0f), next(nullptr) {}
};
static_assert(sizeof(UnkSegNode_l2a7dcc) == 0x20, "UnkSegNode_l2a7dcc layout");

struct UnkSegList_l2a7dcc : base::UnkVtableList<UnkSegNode_l2a7dcc> {
    // Takes `node` out of the list and frees it (base::UnkLinkedList's Remove, written on the whole list).
    void Erase(UnkSegNode_l2a7dcc* node) {
        UnkSegNode_l2a7dcc* prev = nullptr;
        for (UnkSegNode_l2a7dcc* it = head; it != nullptr;) {
            UnkSegNode_l2a7dcc* next = it->next;
            if (it == node) {
                if (prev != nullptr) {
                    prev->next = next;
                    if (tail == node)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                allocator->Free(node);
                return;
            }
            prev = it;
            it = next;
        }
    }

    // Whether the list has the segment.
    bool Has(const UnkSegment2D& seg) const {
        for (UnkSegNode_l2a7dcc* node = head; node != nullptr; node = node->next)
            if (fn_7100125b70(reinterpret_cast<const UnkVec4fE*>(node), reinterpret_cast<const UnkVec4fE*>(&seg)))
                return true;
        return false;
    }
    void Add(const UnkSegment2D& seg) {
        void* memory = allocator->Allocate(sizeof(UnkSegNode_l2a7dcc), 8, flags);
        if (memory != nullptr)
            PushBack(new (memory) UnkSegNode_l2a7dcc(seg));
    }
};

// A list on the stack that frees its nodes.
template <class T, auto* Vtable>
struct UnkStackNode_l2a7dcc {
    T value;
    UnkStackNode_l2a7dcc* next;  // 0x8
};

template <class T, auto* Vtable>
struct UnkStackList_l2a7dcc : base::UnkVtableList<UnkStackNode_l2a7dcc<T, Vtable>> {
    using Node = UnkStackNode_l2a7dcc<T, Vtable>;

    UnkStackList_l2a7dcc() {
        SetVtable();
        this->count = 0;
        this->head = nullptr;
        this->tail = nullptr;
        this->allocator = GetDefaultAllocator();
        this->flags = 0x13;
    }
    ~UnkStackList_l2a7dcc() {
        SetVtable();
        for (Node* node = this->head; node != nullptr;) {
            Node* next = node->next;
            this->allocator->Free(node);
            node = next;
        }
    }

private:
    void SetVtable() { this->vtable = reinterpret_cast<char*>(Vtable) + 0x10; }
};

using UnkPoints_l2a7dcc = UnkStackList_l2a7dcc<CVector2D, g_unk_7101a21030>;
using UnkKeys_l2a7dcc = UnkStackList_l2a7dcc<f32, g_unk_7101a1bdf8>;
using UnkIds_l2a7dcc = UnkStackList_l2a7dcc<u32, g_unk_7101a21050>;

// The ends of two overlapping segments in order along a direction, each with the segments it lies on.
struct UnkProjection_l2a7dcc {
    UnkPoints_l2a7dcc* points;
    UnkKeys_l2a7dcc* keys;
    UnkIds_l2a7dcc* ids;
    CVector2D* direction;
    CVector2D* origin;

    void Add(const CVector2D& point, s32 id) {
        fn_71002a8f58(reinterpret_cast<UnkProjection_ovb0229*>(this),
                      reinterpret_cast<const UnkPoint_ovb0229*>(&point), id);
    }
};

struct UnkPolygon_l2a7dcc {
    u8 data[0x48];
};

// What std::function calls through: a callable behind libc++'s __base vtable.
struct UnkCallable_l2a7dcc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool Call(const UnkSegment2D& segment, u32&& depth, CRntString&& indent);
};

// std::function<bool(const UnkSegment2D&, u32, CRntString)> as far as a call needs it.
struct UnkCallback_l2a7dcc {
    alignas(16) u8 buffer[0x20];
    UnkCallable_l2a7dcc* callable;  // 0x20

    bool operator()(const UnkSegment2D& segment, u32 depth, CRntString indent) const {
        if (!callable)
            unit365::__throw_bad_function_call();
        return callable->Call(segment, static_cast<u32&&>(depth), static_cast<CRntString&&>(indent));
    }
};

// What fn_71002a9170 reports a part with.
struct UnkPartReporter_l2a7dcc {
    UnkCallback_l2a7dcc* callback;
    UnkSegList_l2a7dcc** segments;
    void* field_0x10;
    base::global::CRntVector<UnkPolygon_l2a7dcc>* polygons;
    u32* depth;
    const CRntString* indent;

    // `normal` is the one of the segment that cut the part's own.
    void Report(const UnkSegment2D& part, bool flip, const UnkVec2Result& normal, bool add, f32 length) {
        fn_71002a9170(reinterpret_cast<UnkReporter_2a9170*>(this), &part, flip,
                      reinterpret_cast<const CVector2D*>(&normal), add, length);
    }
};

struct UnkCutter_l2a7dcc {
    UnkCallback_l2a7dcc* callback;
    base::global::CRntVector<UnkPolygon_l2a7dcc>* polygons;
    void* field_0x10;
    UnkSegList_l2a7dcc** segments;
    UnkSegList_l2a7dcc* open;
};

// The cutter as a std::function holds it.
struct UnkCutterFunc_l2a7dcc {
    void* vtable;
    UnkCutter_l2a7dcc cutter;  // 0x8
};

static inline bool IsNearZero(f32 v, f32 tolerance) { return v - tolerance <= 0.0f && v + tolerance >= 0.0f; }

inline bool IsNear_l2a7dcc(CVector2D a, const CVector2D& b) { return IsNear(a.x, b.x) && IsNear(a.y, b.y); }

// These are not `static`: that would load both coordinates before the first compare (base/math/CVectorOps.h).
// Whether the points are the segment's ends, either way round.
inline bool AreEnds_l2a7dcc(const UnkSegment2D& seg, CVector2D a, CVector2D b) {
    return (IsNear_l2a7dcc(a, seg.start) && IsNear_l2a7dcc(b, seg.end)) ||
           (IsNear_l2a7dcc(a, seg.end) && IsNear_l2a7dcc(b, seg.start));
}

// Whether the segments only touch: the first two points are one of them and the last two the other.
inline bool AreJoined_l2a7dcc(const UnkSegment2D& first, const UnkSegment2D& second, CVector2D a, CVector2D b,
                              CVector2D c) {
    if (AreEnds_l2a7dcc(first, a, b))
        return AreEnds_l2a7dcc(second, b, c);
    return AreEnds_l2a7dcc(second, a, b) && AreEnds_l2a7dcc(first, b, c);
}

// A coordinate rounded to the nearest multiple of the grid cell, away from zero on a tie.
static inline f32 Snap(f32 v) {
    const f32 grid = g_unk_7101648c88;
    f32 a = __builtin_fabsf(v);
    f32 down = grid * (f32)(s32)(a / grid);
    f32 r = a - down > grid * 0.5f ? grid + down : down;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline CVector2D SnapPoint(const CVector2D& p) { return CVector2D{Snap(p.x), Snap(p.y)}; }

static inline CVector2D Direction(const UnkSegment2D& seg) {
    CVector2D direction = seg.end - seg.start;
    f32 length = Length(direction);
    if (length != 0.0f)
        return direction * (1.0f / length);
    return direction;
}

static inline f32 DistanceSq(const UnkSegment2D& seg, const CVector2D& point, f32* t) {
    return fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&seg), &point, nullptr, t);
}

static inline bool CutSegment(const UnkCutter_l2a7dcc* self, const UnkSegment2D& seg, u32 depth, CRntString indent) {
    if (self->open->Has(seg))
        return false;

    bool cut = false;
    for (UnkSegNode_l2a7dcc* node = self->open->head; node != nullptr; node = node->next) {
        UnkSegment2D other;
        other.start.x = node->start.x;
        other.start.y = node->start.y;
        other.end.x = node->end.x;
        other.end.y = node->end.y;
        other.field_0x10 = -1.0f;
        f32 distance;
        f32 s;
        f32 t;
        CVector2D at = {0.0f, 0.0f};
        CVector2D other_at = {0.0f, 0.0f};
        fn_7100126550(&seg, &other, &distance, &s, &t, &at, &other_at);
        if (IsNearZero(distance, 0.1f)) {
            CVector2D snapped = SnapPoint(at);
            at = snapped;
            other_at = snapped;

            f32 dot = Dot(Direction(seg), Direction(other));
            if (IsNear(__builtin_fabsf(dot), 1.0f)) {
                // Parallel: they overlap, unless they only join end to end.
                UnkPoints_l2a7dcc points;
                UnkKeys_l2a7dcc keys;
                UnkIds_l2a7dcc ids;
                CVector2D direction = Direction(seg);
                CVector2D origin = {seg.start.x, seg.start.y};
                UnkProjection_l2a7dcc projection = {&points, &keys, &ids, &direction, &origin};
                if (dot > 0.0f) {
                    projection.Add(seg.start, 1);
                    projection.Add(seg.end, 1);
                    projection.Add(other.start, 1);
                    projection.Add(other.end, 1);
                } else {
                    f32 along = -1.0f;
                    projection.Add(seg.start, IsNearZero(DistanceSq(other, seg.start, &along), 0.1f) ? 3 : 1);
                    projection.Add(seg.end, IsNearZero(DistanceSq(other, seg.end, &along), 0.1f) ? 3 : 1);
                    projection.Add(other.start, IsNearZero(DistanceSq(seg, other.start, &along), 0.1f) ? 3 : 2);
                    projection.Add(other.end, IsNearZero(DistanceSq(seg, other.end, &along), 0.1f) ? 3 : 2);
                }

                bool joined = false;
                if (points.count == 3) {
                    const UnkPoints_l2a7dcc::Node* point = points.head;
                    CVector2D a = {point->value.x, point->value.y};
                    point = point->next;
                    CVector2D b = {point->value.x, point->value.y};
                    point = point->next;
                    CVector2D c = {point->value.x, point->value.y};
                    joined = AreJoined_l2a7dcc(seg, other, a, b, c);
                }
                if (!joined && points.count >= 3) {
                    self->open->Erase(node);
                    // Each part between two neighbouring ends, once for each of the segments it lies on.
                    UnkPoints_l2a7dcc::Node* point = points.head;
                    UnkIds_l2a7dcc::Node* id = ids.head;
                    for (;;) {
                        const u32& last_id = id->value;
                        UnkPoints_l2a7dcc::Node* next_point = point->next;
                        if (next_point == nullptr)
                            break;
                        UnkIds_l2a7dcc::Node* next_id = id->next;
                        if (next_id == nullptr)
                            break;
                        const CVector2D& last_point = point->value;
                        point = next_point;
                        id = next_id;
                        if ((id->value & 1) && (last_id & 1)) {
                            UnkSegment2D part(last_point, point->value);
                            (*self->callback)(part, depth, CRntString_ConcatCString(&indent, "  "));
                        }
                        if ((id->value & 2) && (last_id & 2)) {
                            UnkSegment2D part(point->value, last_point);
                            (*self->callback)(part, depth, CRntString_ConcatCString(&indent, "  "));
                        }
                    }
                    cut = true;
                    break;
                }
            } else {
                // They cross, unless they meet at an end of each.
                UnkSegment2D before(seg.start, at);
                UnkSegment2D after(at, seg.end);
                UnkSegment2D other_before(other.start, other_at);
                UnkSegment2D other_after(other_at, other.end);
                f32 before_length = fn_7100125fbc(&before);
                f32 after_length = fn_7100125fbc(&after);
                f32 other_before_length = fn_7100125fbc(&other_before);
                f32 other_after_length = fn_7100125fbc(&other_after);
                if (!((IsNear(before_length, 0.0f) || IsNear(after_length, 0.0f)) &&
                      (IsNear(other_before_length, 0.0f) || IsNear(other_after_length, 0.0f)))) {
                    self->open->Erase(node);
                    UnkPartReporter_l2a7dcc reporter = {self->callback,   self->segments, self->field_0x10,
                                                        self->polygons, &depth,         &indent};
                    bool cuts_other = !IsNear(other_before_length, 0.0f) && !IsNear(other_after_length, 0.0f);
                    bool cuts_seg = !IsNear(before_length, 0.0f) && !IsNear(after_length, 0.0f);
                    reporter.Report(before, true, fn_7100125e78(&other), cuts_other, before_length);
                    reporter.Report(after, false, fn_7100125e78(&other), cuts_other, after_length);
                    reporter.Report(other_before, true, fn_7100125e78(&seg), cuts_seg, other_before_length);
                    reporter.Report(other_after, false, fn_7100125e78(&seg), cuts_seg, other_after_length);
                    cut = true;
                    break;
                }
            }
        }
    }
    if (cut)
        return true;

    self->open->Add(seg);
    // The far side, for each polygon that the segment leaves.
    for (u64 i = 0; i < depth && i < self->polygons->count; i++) {
        if (fn_7100293b58(&seg, reinterpret_cast<UnkEntry*>(&self->polygons->data[i]))) {
            UnkSegList_l2a7dcc** segments = self->segments;
            UnkSegment2D reversed(seg.end, seg.start);
            if (!(*segments)->Has(reversed))
                (*segments)->Add(reversed);
        }
    }
    return false;
}

bool fn_71002a7dcc(const UnkCutterFunc_l2a7dcc* self, const UnkSegment2D* seg, const u32* depth, CRntString* indent) {
    return CutSegment(&self->cutter, *seg, *depth, std::move(*indent));
}
