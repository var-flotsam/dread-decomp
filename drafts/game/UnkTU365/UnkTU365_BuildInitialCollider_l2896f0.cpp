// UnkTU365 (navmesh generator unit): creates the initial scenario collider and fills its polygon
// collection shape with the scenario's outlines, joining the open ones end to end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"

struct UnkEntry;
struct UnkList_l289ec0;
struct UnkObj_l289ec0;
struct UnkNameRef_l289ec0;

// Appends the source outline's points to `dst` (at its front when `front`).
void fn_7100289fdc(UnkTileOutline* src, UnkTileOutline* dst, bool front, bool open);

// The grid the outline ends are snapped to.
extern const f32 g_unk_7101648c88;

// The collider the manager creates.
struct UnkCollider_l2896f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(u32 flags);
};

// The scenario's collision shape: its outlines when its type is 0x10.
struct UnkScenarioShape_l2896f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();

    u8 pad_0x8[0xa0];
    base::global::CRntVector<UnkTileOutline> outlines;  // 0xa8
};
static_assert(__builtin_offsetof(UnkScenarioShape_l2896f0, outlines) == 0xa8, "layout");

struct UnkScenarioData_l2896f0 {
    u8 pad_0x0[0x158];
    UnkScenarioShape_l2896f0* field_0x158;
};

struct UnkScenarioInfo_l2896f0 {
    u8 pad_0x0[0x10];
    UnkScenarioData_l2896f0* field_0x10;
};

struct UnkScenario_l2896f0 {
    u8 pad_0x0[0x850];
    UnkScenarioInfo_l2896f0* field_0x850;
};

// The collision manager, created on first use.
static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

static inline UnkCollider_l2896f0* CreateCollider(UnkManager_7100863a8c* manager, void* owner, base::global::CStrId name) {
    return reinterpret_cast<UnkCollider_l2896f0*>(fn_7100289ec0(reinterpret_cast<UnkList_l289ec0*>(manager), owner, reinterpret_cast<const UnkNameRef_l289ec0*>(&name)));
}

static inline UnkTileOutlines* NewPolygonCollectionShape() {
    void* mem = AllocateObject(0x120, 7);
    fn_7100d62b04(mem);
    return static_cast<UnkTileOutlines*>(mem);
}

// Gives the collider a new, empty polygon collection shape and returns it.
static inline UnkTileOutlines* AttachPolygonCollection(UnkCollider_l2896f0* collider) {
    UnkTileOutlines* shape = NewPolygonCollectionShape();
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(collider),
                       reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    return shape;
}

static inline const base::math::CVector2D& XY(const UnkTilePoint& p) {
    return reinterpret_cast<const base::math::CVector2D&>(p);
}

// The outline's first segment.
static inline UnkSegment2D FirstSegment(UnkTileOutline* o) {
    UnkTilePoint* p = o->points.data;
    return UnkSegment2D(XY(p[0]), XY(o->points.count == 1 ? p[0] : p[1]));
}

// The outline's last segment: back to the first point when it is closed.
static inline UnkSegment2D LastSegment(UnkTileOutline* o) {
    bool open = reinterpret_cast<const u8&>(o->field_0x2c) == 0;
    u32 count = o->points.count;
    bool nonempty = count != 0;
    UnkTilePoint* p = o->points.data;
    u32 edges = count - static_cast<u32>(nonempty & open);
    return UnkSegment2D(XY(p[edges - 1]), XY(nonempty & open ? p[edges] : p[0]));
}

// `v` rounded to the nearest multiple of the grid.
static inline f32 Snap(f32 v) {
    const f32 grid = g_unk_7101648c88;
    f32 a = __builtin_fabsf(v);
    f32 down = grid * (f32)(s32)(a / grid);
    f32 r = a - down > grid * 0.5f ? grid + down : down;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline base::math::CVector2D SnapPoint(const base::math::CVector2D& p) {
    return base::math::CVector2D{Snap(p.x), Snap(p.y)};
}

static inline void SnapSegment(UnkSegment2D& s) {
    s.field_0x10 = -1.0f;
    s.start = SnapPoint(s.start);
    s.end = SnapPoint(s.end);
}

static inline bool Within(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

// Appends `value`, growing the list to the next multiple of its step when it is full; it hangs when that
// leaves no room, as base::global::CRntVector does.
template <class T>
static inline void Append(base::global::CRntVector<T>& list, const T& value) {
    u32 n = list.count;
    u32 capacity = list.capacity;
    if (capacity <= n && list.step != 0)
        capacity = list.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    if (list.capacity < capacity) {
        T* data = static_cast<T*>(list.allocator->Allocate((u64)capacity * sizeof(T), 8, list.flags));
        if (list.data)
            __builtin_memcpy(data, list.data, (u64)list.count * sizeof(T));
        if (list.data)
            list.allocator->Free(list.data);
        list.data = data;
        list.capacity = capacity;
    }
    list.data[list.count] = value;
    ++list.count;
}

// Removes the element at `index`, moving the later ones down.
template <class T>
static inline void Erase(base::global::CRntVector<T>& list, u64 index) {
    if (static_cast<u32>(index) < list.count) {
        __builtin_memcpy(&list.data[index], &list.data[index + 1],
                         (u64)(list.count - static_cast<u32>(index) - 1) * sizeof(T));
        --list.count;
    }
}

static inline bool Near(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return Within(a.x, b.x) && Within(a.y, b.y);
}

// Creates the collider in *out and fills its shape from the scenario's outlines, joining each open
// outline with the ones whose ends meet it.
void fn_71002896f0(void* owner, UnkScenario_l2896f0* scenario, UnkCollider_l2896f0** out) {
    base::global::CStrId name("InitialScenarioCollider", true);
    if (scenario) {
        *out = CreateCollider(Manager(), owner, name);
        UnkTileOutlines* shape = AttachPolygonCollection(*out);
        UnkScenarioShape_l2896f0* src = scenario->field_0x850->field_0x10->field_0x158;
        if (src && src->GetType() == 0x10) {
            base::global::CRntVector<UnkTileOutline*> pending(0xf);
            pending.Reserve(src->outlines.count);
            for (UnkTileOutline* o = src->outlines.begin(); o != src->outlines.end(); ++o)
                Append(pending, o);

            while (pending.count != 0) {
                UnkTileOutline* first = pending[0];
                pending.EraseAt(0);
                UnkTileOutline outline;
                fn_7100289fdc(first, &outline, true, true);
                if (!first->field_0x2c) {
                    bool closed;
                    do {
                        UnkSegment2D head = FirstSegment(&outline);
                        UnkSegment2D tail = LastSegment(&outline);
                        closed = false;
                        for (u64 i = 0; i < pending.count; ++i) {
                            UnkTileOutline* other = pending[i];
                            if (other->field_0x2c)
                                continue;
                            UnkSegment2D other_head = FirstSegment(other);
                            SnapSegment(other_head);
                            if (!Within(other_head.start.x, tail.end.x))
                                continue;
                            if (!Within(other_head.start.y, tail.end.y))
                                continue;
                            UnkSegment2D other_tail = LastSegment(other);
                            SnapSegment(other_tail);
                            if (Near(head.start, other_tail.end)) {
                                closed = true;
                                fn_7100289fdc(other, &outline, false, false);
                            } else {
                                fn_7100289fdc(other, &outline, false, true);
                            }
                            Erase(pending, i);
                            break;
                        }
                    } while (!closed);
                }
                fn_7100119f98(&outline, true);
                fn_7100d62e04(shape, &outline);
            }
            pending.Free();
        }
    }
    (*out)->vf_0x60(1);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(*out), true);
}
