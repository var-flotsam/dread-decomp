// UnkTU365 (navmesh generator unit): creates the initial scenario collider and fills its polygon
// collection shape with the scenario's outlines, joining the open ones end to end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/Unk2_7100a48de8.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkScenario.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_EdgePairs.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCollisionObject;
struct UnkEntry;
struct UnkNavGenerator_ovb0229;

// Copies the edges of `source`, snapped to the grid, onto the end of `target`: with its first point when
// `add_start`, with its last one when `add_end`.
void fn_7100289fdc(UnkTileOutline* source, UnkTileOutline* target, bool add_start, bool add_end);

extern const f32 g_unk_7101648c88;  // the size of a grid cell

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

static inline Unk2_7100a48de8* CreateCollider(UnkManager_7100863a8c* manager, void* owner,
                                              base::global::CStrId name) {
    return reinterpret_cast<Unk2_7100a48de8*>(fn_7100289ec0(manager, owner, &name));
}

static inline UnkTileOutlines* NewPolygonCollectionShape() {
    void* mem = AllocateObject(0x120, 7);
    fn_7100d62b04(static_cast<UnkPolygonCollectionShape_b42a3*>(mem));
    return static_cast<UnkTileOutlines*>(mem);
}

// Gives the collider a new, empty polygon collection shape and returns it.
static inline UnkTileOutlines* AttachPolygonCollection(Unk2_7100a48de8* collider) {
    UnkTileOutlines* shape = NewPolygonCollectionShape();
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(collider),
                       reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    return shape;
}

// The outline's first segment.
static inline UnkSegment2D FirstSegment(UnkTileOutline* o) {
    return polygon_edges::EdgeAt(reinterpret_cast<UnkPolygon2D*>(o), 0);
}

// The outline's last segment: back to the first point when it is closed.
static inline UnkSegment2D LastSegment(UnkTileOutline* o) {
    auto* p = reinterpret_cast<UnkPolygon2D*>(o);
    return polygon_edges::EdgeAt(p, polygon_edges::EdgeCount(p) - 1);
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

// An entry of the list of outlines still to be joined.
struct UnkOutlineRef_l2896f0 {
    UnkTileOutline* outline;

    UnkOutlineRef_l2896f0(UnkTileOutline* o) : outline(o) {}
    ~UnkOutlineRef_l2896f0() { outline = nullptr; }
};

// Removes the entry at `index`, moving the later ones down.
static inline void Erase(base::global::CRntVector<UnkOutlineRef_l2896f0>& list, u64 index) {
    if (static_cast<u32>(index) < list.count) {
        __builtin_memcpy(&list.data[index], &list.data[index + 1],
                         (u64)(list.count - static_cast<u32>(index) - 1) * sizeof(UnkOutlineRef_l2896f0));
        --list.count;
    }
}

static inline bool Near(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return Within(a.x, b.x) && Within(a.y, b.y);
}

// Creates the collider in *result and fills its shape from the scenario's outlines, joining each open
// outline with the ones whose ends meet it.
void fn_71002896f0(UnkNavGenerator_ovb0229* self, u8* arg, UnkCollisionObject** result) {
    auto* scenario = reinterpret_cast<UnkScenario*>(arg);
    auto** out = reinterpret_cast<Unk2_7100a48de8**>(result);
    base::global::CStrId name("InitialScenarioCollider", true);
    if (scenario) {
        *out = CreateCollider(Manager(), self, name);
        UnkTileOutlines* shape = AttachPolygonCollection(*out);
        UnkShape_l2a3088* source = reinterpret_cast<UnkOwner_l2a3088*>(scenario->field_0x850->target)->shape;
        if (source && source->GetKind() == 0x10) {
            base::global::CRntVector<UnkOutlineRef_l2896f0> pending(0xf);
            pending.Reserve(source->outline_count);
            for (UnkTileOutline* outline = source->outlines; outline != source->outlines + source->outline_count;
                 ++outline)
                pending.PushBack(outline);

            while (pending.begin() != pending.end()) {
                UnkTileOutline* first = pending[0].outline;
                Erase(pending, 0);
                UnkTileOutline outline;
                fn_7100289fdc(first, &outline, true, true);
                for (bool closed = first->field_0x2c; !closed;) {
                    UnkSegment2D head = FirstSegment(&outline);
                    UnkSegment2D tail = LastSegment(&outline);
                    for (u64 i = 0; i < pending.count; ++i) {
                        UnkTileOutline* other = pending[i].outline;
                        if (other->field_0x2c)
                            continue;
                        UnkSegment2D other_head = FirstSegment(other);
                        SnapSegment(other_head);
                        if (!Within(other_head.start.x, tail.end.x) || !Within(other_head.start.y, tail.end.y))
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
