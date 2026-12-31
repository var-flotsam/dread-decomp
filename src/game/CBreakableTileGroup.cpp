// The CBreakableTileGroup unit (tools/tu_map.py: 0x7100c9da0c-0x7100ca3890, whose reflected class
// is CBreakableTileGroup): a group of breakable tiles (0xa8 bytes each, in an array at +0x48 of the
// group) and the tiles' state changes. The group is probably the reflected CBreakableTileGroup; the
// names and layouts here are placeholders.
// Holds fn_7100c9e2a8 (whether a tile may respawn), fn_7100c9e6ac (a tile's state change) and
// fn_7100ca2978 (the tiles a shape touches).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/FixedVector.h"
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBreakableTileGroup.h"
#include "game/CGrabComponent.h"
#include "game/UnkBlock_7100c9e6ac.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkHelper.h"
#include "game/UnkQueryObj.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "game/UnkTU811.h"
#include "game/UnkTileGroup.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTileOutlineList.h"
#include "game/UnkTilePoint.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include "game/UnkPlayer.h"

namespace base {
template <class Arg>
struct DeferredCallback;
}

struct UnkTileGroup;

static_assert(sizeof(UnkQueryObj) == 0xa8, "UnkQueryObj placeholder layout");

static const u64 kNoRenderObject = 0xffffffff;

// The deferred callbacks told of every state change, with an UnkBlock_7100c9e6ac.
using UnkTileEventSet = base::DeferredSet<base::DeferredCallback<const void*>>;
extern UnkTileEventSet g_unk_7172795e08;

void fn_7100c9ea2c(UnkQueryObj* self);
void fn_7100c9eb08(UnkQueryObj* self, s32 old_state, s32 new_state, bool a, bool b);
void fn_7100ca34f0(UnkTileGroup* self);
void fn_7100ca34f4(UnkTileGroup* self, u32 a, u32 b);
f32 fn_7100ca6af8(u32 type);
void fn_7100ca7388(UnkGameManagerSub_0x1af8* self, u32 group, u32 a, u32 b);

// The tile size (a float in .rodata, reached through the GOT).
extern const f32 g_unk_710164ba70;

// A collision shape (0xc0 bytes) built from a 2D box (fn_7100d5e1f8) and destroyed by
// fn_7100d5e2c8.
struct UnkBox2D {
    f32 min_x, min_y, max_x, max_y;

    UnkBox2D(f32 min_x_, f32 min_y_, f32 max_x_, f32 max_y_)
        : min_x(min_x_), min_y(min_y_), max_x(max_x_), max_y(max_y_) {}
};

// The hits of a collision query: an inline array of up to eight 0x48-byte records after the count,
// each starting with two reference-counted pointers (the hit object's handle first). The
// destructor (vtable g_unk_7101a23478) releases both, as fn_7100331700 does.
struct UnkHitComponent : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    void* field_0x30;
};
struct UnkHitEntity {
    u8 pad_0x0[0x10];
    UnkHitComponent* field_0x10;  // the hit component
};
struct UnkHitHandle : UnkRefObject {
    UnkHitEntity* field_0x10;
};
struct __attribute__((packed)) UnkHitRecord {
    UnkHitHandle* field_0x0;
    UnkRefObject* field_0x8;
    u8 pad_0x10[0x38];
};

static inline void ReleaseRef(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

struct __attribute__((packed)) UnkHitList {
    void** vtable;
    u32 count;
    u8 storage[8 * sizeof(UnkHitRecord)];

    UnkHitRecord* items() { return reinterpret_cast<UnkHitRecord*>(storage); }

    UnkHitList() {
        vtable = g_unk_7101a23478 + 2;
        count = 0;
    }
    ~UnkHitList() {
        vtable = g_unk_7101a23478 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef(items()[i].field_0x8);
            ReleaseRef(items()[i].field_0x0);
        }
        count = 0;
    }
    UnkHitRecord* begin() { return items(); }
    UnkHitRecord* end() { return items() + count; }
};

// The objects fn_7100552d7c lists: a tile may not come back while one of them has a +0x1b8 whose
// +0x70 is 2.
struct UnkListedState {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};
struct UnkListedOwner {
    u8 pad_0x0[0x1b8];
    UnkListedState* field_0x1b8;
};
struct UnkListedEntity {
    u8 pad_0x0[0x30];
    UnkListedOwner* field_0x30;
};
struct UnkListedItem {
    u8 pad_0x0[0x10];
    UnkListedEntity* field_0x10;
};

// The collision query (src/game_hi/fn_7100d5b484.cpp, whose names for the tree, the shape and the
// matrix these are).
struct UnkTree;
struct UnkShape;
struct UnkMtx44;
void* fn_7100c9ff5c(void* p);

static inline void SetIdentity(base::math::Matrix44* m) {
    *m = base::math::Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// Whether the hit is a collision component that fn_7100c9ff5c maps to something.
static inline bool IsAllowedHit_7100c9e2a8(UnkHitRecord* it) {
    UnkHitComponent* c = it->field_0x0->field_0x10->field_0x10;
    return c && fn_710009d50c(c->refl_GetDynamicClass(), fn_710085fc44()) && fn_7100c9ff5c(c->field_0x30) != nullptr;
}

// Whether a broken tile may come back: nothing may overlap its square (for a type 7 tile, only
// collision components that fn_7100c9ff5c maps to something), the player must not be inside or
// just beside it, and none of fn_7100552d7c's objects may be in state 2.
bool fn_7100c9e2a8(UnkQueryObj* self) {
    UnkGameManager* gm = g_unk_7101d47310;
    if (gm->field_0x608) {
        if (void* tracker = gm->field_0x608->field_0x820) {
            UnkCollisionShape shape;
            {
                f32 x = self->field_0x28;
                f32 y = self->field_0x2c;
                UnkBox2D box(x, y, x + g_unk_710164ba70, y + g_unk_710164ba70);
                fn_7100d5e1f8(&shape, &box);
            }
            bool ok = true;
            {
                UnkHitList hits;
                base::math::Matrix44 identity;
                SetIdentity(&identity);
                if (QueryCollisionTreeForTransformedShapeOverlaps(static_cast<UnkTree*>(tracker), 0x2000, reinterpret_cast<UnkShape*>(&shape),
                                   reinterpret_cast<const UnkMtx44*>(&identity), &hits, 0)) {
                    if (self->field_0x4 == 7) {
                        for (UnkHitRecord *it = hits.begin(), *end = hits.end(); ok & (it != end); ++it)
                            ok = IsAllowedHit_7100c9e2a8(it);
                    } else {
                        ok = false;
                    }
                }
            }
            fn_7100d5e2c8(&shape);
            if (!ok)
                return false;
        }
    }
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player && player->field_0x260 && fn_710113d83c(player->field_0x260))
        return false;
    player = fn_7100dec788(g_unk_7101d47310);
    if (player && player->field_0x1f0) {
        UnkHelper* h = player->field_0x208;
        if (h && fn_71009e12d0(h) && !fn_71009e6434(h)) {
            f32 size = g_unk_710164ba70;
            f32 half = size * 0.5f;
            base::math::Vector3 pos = fn_71009ebe68(h);
            f32 dy = half + self->field_0x2c - pos.y;
            bool tall = h->vf_0x3b8();
            if (dy >= -1.1920929e-07f && dy <= (tall ? size + size : size) + 1.1920929e-07f) {
                f32 dx = half + self->field_0x28 - pos.x;
                if (pos.x > self->field_0x28) {
                    if (dx > size * -1.1f && dx < 0.0f)
                        return false;
                } else {
                    if (dx < size * 1.1f && dx > 0.0f)
                        return false;
                }
            }
        }
    }
    bool result = true;
    base::global::CRntVector<UnkListedItem*>* items = fn_7100552d7c();
    for (UnkListedItem **it = items->data, **end = it + items->count; it != end; ++it) {
        UnkListedOwner* owner = (*it)->field_0x10->field_0x30;
        if (owner && owner->field_0x1b8)
            result &= owner->field_0x1b8->field_0x70 != 2;
    }
    return result;
}

static inline u64 LayerKey(const base::global::CStrId& id) {
    return id.data->Key();
}

static inline bool HasLayer(const UnkQueryObj* self) {
    return self->field_0x30->field_0x14 && self->field_0x20.data != &g_string_pool->empty;
}

static inline void ReleaseRenderObject(UnkQueryObj* self) {
    if (self->field_0x48 != kNoRenderObject) {
        fn_7100219e10(g_unk_7101d47300, self->field_0x48);
        self->field_0x48 = kNoRenderObject;
    }
}

// Switches a tile to `state`; a tile already there is only refreshed when it is hit (1).
void fn_7100c9e6ac(UnkQueryObj* self, u32 state, bool a, bool b) {
    if (self->state == (s32)state) {
        if (state == 1)
            fn_7100ca34f4(self->field_0x30, self->field_0x8, self->field_0xc);
        return;
    }
    if (self->state == 0 && HasLayer(self))
        fn_7100219c6c(g_unk_7101d47300, false, LayerKey(self->field_0x20), 0, true);
    s32 old_state = self->state;
    self->state = state;
    if (state == 1) {
        fn_7100c9ea2c(self);
        if (self->field_0x48 != kNoRenderObject) {
            base::math::Vector3 pos(0.0f, 0.0f, 0.0f);
            base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
            fn_7100ca0c40(self->field_0x30, self->field_0x0, &pos);
            fn_7100ca0c78(self->field_0x30, self->field_0x0, &pos, &scale);
            base::math::Matrix44 m = fn_71000791a8(pos, g_unk_710164ba64, scale);
            fn_7100219e64(g_unk_7101d47300, self->field_0x48, &m);
        }
    } else if (state == 2) {
        ReleaseRenderObject(self);
        if (!self->field_0x3c)
            self->field_0x10 = fn_7100ca6af8(self->field_0x4);
        self->field_0x1c = self->field_0x18;
    } else if (state == 0) {
        ReleaseRenderObject(self);
        if (HasLayer(self))
            fn_7100219c6c(g_unk_7101d47300, true, LayerKey(self->field_0x20), 0, false);
    }
    fn_7100c9eb08(self, old_state, self->state, a, b);
    if (state == 2) {
        fn_7100ca34f0(self->field_0x30);
        fn_7100ca7388(g_unk_7101d47310->field_0x1af8, self->field_0x30->field_0x10, self->field_0x8,
                      self->field_0xc);
    }
    // The event: the group, the tile, the old state and the new one.
    UnkBlock_7100c9e6ac event(self->field_0x30->field_0x10, self->field_0x0, old_state, self->state);
    fn_7100ca0118(&g_unk_7172795e08, &event);
}

// What fn_7100ca2978 reports for each tile a shape touches: the point (the tile's centre at the
// group's z), the direction from the tile's corner to it, the side of the tile it is on and flags.
struct UnkTileContact {
    base::math::CVector3D pos;
    base::math::CVector3D dir;
    base::math::CVector3D normal;
    u32 field_0x24;
    u32 flags;

    UnkTileContact(f32 x, f32 y) : dir(), normal(), field_0x24(0) {
        pos.x = x;
        pos.y = y;
        flags = 8;
    }
    UnkTileContact(const UnkTileContact& o) {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
        dir.x = o.dir.x;
        dir.y = o.dir.y;
        dir.z = o.dir.z;
        normal.x = o.normal.x;
        normal.y = o.normal.y;
        normal.z = o.normal.z;
        field_0x24 = o.field_0x24;
        flags = o.flags;
    }
};
struct UnkTileHit {
    s32 id;
    UnkTileContact contact;

    UnkTileHit(s32 id_, const UnkTileContact& contact_) : id(id_), contact(contact_) {}
};
static_assert(sizeof(UnkTileHit) == 0x30, "UnkTileHit placeholder layout");

// The visitor's result, returned through x8 and dropped.
struct UnkTileVisitResult {
    u64 value;
    UnkTileVisitResult(const UnkTileVisitResult& other) : value(other.value) {}
};

struct UnkTileQueryShape {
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
    virtual bool vf_0x50(const base::math::CVector2D& point);  // whether the shape holds the point
};

struct UnkTileVisitor {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkTileVisitResult vf_0x10(const UnkTileHit* hit);
};

extern "C" f32 sqrtf(f32);

// Reports every tile that is not broken and whose centre `shape` holds to `visitor`; whether there
// was one.
bool fn_7100ca2978(UnkTileGroup* self, UnkTileQueryShape* shape, void* unused, UnkTileVisitor* visitor) {
    u64 i = 0;
    bool any = false;
    for (; i < self->field_0x40; ++i) {
        UnkQueryObj* tile = &self->field_0x48[i];
        if (tile->state == 2)
            continue;
        f32 x = tile->field_0x28;
        f32 y = tile->field_0x2c;
        f32 cx = x + 50.0f;
        f32 cy = y + 50.0f;
        if (!shape->vf_0x50(base::math::CVector2D{cx, cy}))
            continue;
        f32 max_y = y + 100.0f;
        f32 max_x = x + 100.0f;
        UnkTileContact contact(cx, cy);
        contact.pos.z = self->field_0x20;
        base::math::CVector3D normal;
        {
            base::math::CVector2D p;
            fn_710007b430(&p, &contact.pos);
            f32 sum_x = x + max_x;
            f32 sum_y = y + max_y;
            f32 mid_x = sum_x * 0.5f;
            f32 mid_y = sum_y * 0.5f;
            f32 dx = p.x - mid_x;
            f32 dy = p.y - mid_y;
            f32 sx = dx < 0.0f ? -1.0f : 1.0f;
            f32 sy = dy < 0.0f ? -1.0f : 1.0f;
            if (__builtin_fabsf(p.x - mid_x) > __builtin_fabsf(p.y - mid_y))
                normal = base::math::CVector3D{sx, 0.0f, 0.0f};
            else
                normal = base::math::CVector3D{0.0f, sy, 0.0f};
        }
        f32 vx = contact.pos.x - x;
        f32 vy = contact.pos.y - y;
        f32 vz = 0.0f;
        f32 inv = 1.0f / (sqrtf(vx * vx + vy * vy + vz * vz) + 0.0001f);
        contact.dir = base::math::CVector3D{vx * inv, vy * inv, vz * inv};
        contact.normal = normal;
        contact.flags |= 0x30;
        UnkTileHit hit(-1, contact);
        visitor->vf_0x10(&hit);
        any = true;
    }
    return any;
}

// The group's tile grid as fn_7100ca1180 reads it: the grid's origin (+0x18; a tile is 100 units
// wide), its size in tiles (+0x24, +0x28) and, per cell, the index of the tile there (+0x58; the
// count at +0x40 or more for none); the collider rebuilt from the outlines (+0xd0) and the outline
// set (+0xd8).
struct UnkTileCollider {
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
};
struct UnkTileOutlines;

struct UnkTileGrid {
    u8 pad_0x0[0x18];
    f32 field_0x18;  // origin x
    f32 field_0x1c;  // origin y
    f32 field_0x20;  // z (UnkTileGroup::field_0x20)
    u32 field_0x24;  // width
    u32 field_0x28;  // height
    u8 pad_0x2c[0x14];
    u32 field_0x40;           // the tile count (UnkTileGroup::field_0x40)
    UnkQueryObj* field_0x48;  // the tiles (UnkTileGroup::field_0x48)
    u8 pad_0x50[0x8];
    u32* field_0x58;
    u8 pad_0x60[0x70];
    UnkTileCollider* field_0xd0;
    UnkTileOutlines* field_0xd8;
};
static_assert(__builtin_offsetof(UnkTileGrid, field_0xd8) == 0xd8, "UnkTileGrid placeholder layout");

static_assert(sizeof(UnkTileOutline) == 0x48, "UnkTileOutline placeholder layout");

struct UnkEntry;
struct UnkVec3_71003e6530;
#include "game/UnkBroadphaseObject.h"
bool fn_7100ca2f9c(UnkTileGroup* self, bool* region, bool* visited, u32 x, u32 y, bool solid);

static inline bool IsInside(u32 width, u32 height, s32 x, s32 y) {
    return x >= 0 && (s32)width > x && y >= 0 && (s32)height > y;
}

// The tile of the cell, null when it has none.
static inline UnkQueryObj* TileOfCell(const UnkTileGrid* g, u32 cell) {
    u32 i = g->field_0x58[cell];
    return i < g->field_0x40 ? &g->field_0x48[i] : nullptr;
}

static inline UnkQueryObj* TileAt(const UnkTileGrid* g, s32 x, s32 y) {
    if (!IsInside(g->field_0x24, g->field_0x28, x, y))
        return nullptr;
    u32 i = g->field_0x58[x + y * g->field_0x24];
    return i < g->field_0x40 ? &g->field_0x48[i] : nullptr;
}

// Whether the tile is there and not broken.
static inline bool IsWhole(const UnkQueryObj* tile) { return tile && tile->state != 2; }

struct UnkTileCell {
    u32 x, y;
};

inline UnkQueryObj* TileAt(const UnkTileGrid* g, const UnkTileCell& cell) {
    if (cell.x < g->field_0x24 && cell.y < g->field_0x28)
        return TileAt(g, (s32)cell.x, (s32)cell.y);
    return nullptr;
}

inline bool IsTileAt(const UnkTileGrid* g, const UnkTileCell& cell) { return IsWhole(TileAt(g, cell)); }

static inline UnkTileCell Offset(const UnkTileCell& cell, s32 dx, s32 dy) {
    return {cell.x + dx, cell.y + dy};
}

static inline base::math::CVector2D Position(const UnkTileCell& cell) { return {(f32)cell.x, (f32)cell.y}; }

// The cell beside `cell` on the side `dir` turns towards: 0 -x, 1 +y, 2 +x, 3 -y.
inline UnkTileCell SideCell_7100ca1180(s32 dir, const base::math::CVector2D& cell) {
    UnkTileCell out;
    switch (dir) {
    case 1: {
        const UnkTileCell at = {(u32)cell.x, (u32)cell.y};
        out.y = at.y + 1;
        out.x = at.x;
        break;
    }
    case 0: {
        const UnkTileCell at = {(u32)cell.x, (u32)cell.y};
        out.y = at.y;
        out.x = at.x - 1;
        break;
    }
    case 3: {
        const UnkTileCell at = {(u32)cell.x, (u32)cell.y};
        out.y = at.y - 1;
        out.x = at.x;
        break;
    }
    default: {
        const UnkTileCell at = {(u32)cell.x, (u32)cell.y};
        out.y = at.y;
        out.x = at.x + 1;
        break;
    }
    }
    return out;
}

static inline bool IsBack(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return __builtin_fabsf(a.x - b.x) < 0.1f && __builtin_fabsf(a.y - b.y) < 0.1f;
}

inline void StepRoundTiles_7100ca1180(s32 dir, const base::math::CVector2D& cell, UnkTileCell& out) {
    switch (dir) {
    case 0: out = Offset(UnkTileCell{(u32)cell.x, (u32)cell.y}, 0, 1); break;
    case 1: out = Offset(UnkTileCell{(u32)cell.x, (u32)cell.y}, 1, 0); break;
    case 3: out = Offset(UnkTileCell{(u32)cell.x, (u32)cell.y}, -1, 0); break;
    default: out = Offset(UnkTileCell{(u32)cell.x, (u32)cell.y}, 0, -1); break;
    }
}

inline UnkTileCell StepRoundEmpty_7100ca1180(s32 dir, const base::math::CVector2D& cell) {
    UnkTileCell out;
    switch (dir) {
    default: out.x = (u32)cell.x; out.y = (u32)cell.y + 1; break;
    case 0: out.x = (u32)cell.x; out.y = (u32)cell.y - 1; break;
    case 1: out.x = (u32)cell.x - 1; out.y = (u32)cell.y; break;
    case 3: out.x = (u32)cell.x + 1; out.y = (u32)cell.y; break;
    }
    return out;
}

// Rebuilds the group's outlines: finds every region of tiles and every region of empty cells
// (fn_7100ca2f9c marks a region and says whether it gets an outline), then walks each one's
// border cell by cell, adding a corner at every turn, until it is back at the start; the tile
// outlines go to fn_7100d62e04 and the empty ones (at the group's z) to fn_7100d62d40. Ends by
// refreshing the collider.
// NON_MATCHING(minor): registers only: the first walk's beside-cell x and y are in each other's
// registers (w10/w11), and three pairs of x and y copies are made in the other order.
void fn_7100ca1180(UnkTileGroup* group) {
    UnkTileGrid* g = reinterpret_cast<UnkTileGrid*>(group);
    fn_7100d633ec(g->field_0xd8);
    bool visited[100] = {};
    UnkTileOutlineList list;
    fn_7100123eb4(&list);
    base::FixedVector<base::math::CVector2D, 100> solids;
    base::FixedVector<base::math::CVector2D, 100> empties;
    u32 solid_count = 0;
    u32 empty_count = 0;
    for (u32 y = 0; y < g->field_0x28; ++y) {
        for (u32 x = 0; x < g->field_0x24; ++x) {
            const u32 cell = x + y * g->field_0x24;
            if (visited[cell])
                continue;
            UnkQueryObj* tile = IsInside(g->field_0x24, g->field_0x28, x, y) ? TileOfCell(g, cell) : nullptr;
            bool region[100] = {};
            if (IsWhole(tile)) {
                if (fn_7100ca2f9c(group, region, visited, x, y, true))
                    solids.At(solid_count++) = base::math::CVector2D{(f32)x, (f32)y};
            } else {
                if (fn_7100ca2f9c(group, region, visited, x, y, false))
                    empties.At(empty_count++) = base::math::CVector2D{(f32)x, (f32)y};
            }
        }
    }

    // Tile regions: keep the region on the left, starting upwards.
    for (u32 i = 0; i < solid_count; ++i) {
        UnkTileOutline outline;
        fn_7100119f98(&outline, 1);
        outline.field_0x28 = 0.0f;
        base::math::CVector2D cell = solids.At(i);
        const base::math::CVector2D start = {g->field_0x18 + cell.x * 100.0f, g->field_0x1c + cell.y * 100.0f};
        base::math::CVector2D corner = start;
        s32 dir = 0;
        do {
            UnkTileCell next;
            StepRoundTiles_7100ca1180(dir, cell, next);
            const base::math::CVector2D from = cell;
            if (IsTileAt(g, next)) {
                const base::math::CVector2D to = {(f32)next.x, (f32)next.y};
                cell = to;
                const UnkTileCell side = SideCell_7100ca1180(dir, to);
                UnkQueryObj* side_tile = TileAt(g, side);
                const base::math::CVector2D beside = Position(side);
                if (IsWhole(side_tile)) {
                    // Turn left round the corner of the cell moved into.
                    cell = beside;
                    corner = base::math::CVector2D{to.x * 100.0f + g->field_0x18, to.y * 100.0f + g->field_0x1c};
                    switch (dir) {
                    case 0:
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 3;
                        break;
                    case 1:
                        corner.y += 100.0f;
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 0;
                        break;
                    case 3:
                        corner.x += 100.0f;
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 2;
                        break;
                    default:
                        corner.x += 100.0f;
                        corner.y += 100.0f;
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 1;
                        break;
                    }
                }
            } else {
                // Turn right round the corner of this cell.
                switch (dir) {
                case 0:
                    corner.x = from.x * 100.0f + g->field_0x18;
                    corner.y = from.y * 100.0f + g->field_0x1c + 100.0f;
                    dir = 1;
                    break;
                case 1:
                    corner.x = from.x * 100.0f + g->field_0x18 + 100.0f;
                    corner.y = from.y * 100.0f + g->field_0x1c + 100.0f;
                    dir = 2;
                    break;
                case 3:
                    corner.x = from.x * 100.0f + g->field_0x18;
                    corner.y = from.y * 100.0f + g->field_0x1c;
                    dir = 0;
                    break;
                default:
                    corner.x = from.x * 100.0f + g->field_0x18 + 100.0f;
                    corner.y = from.y * 100.0f + g->field_0x1c;
                    dir = 3;
                    break;
                }
                {
                    UnkTilePoint point = {corner.x, corner.y, 0.0f};
                    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                }
            }
        } while (outline.points.count == 0 || !IsBack(corner, start));
        fn_7100d62e04(g->field_0xd8, &outline);
    }

    // Empty regions: keep the tiles on the right, starting along +x.
    for (u32 i = 0; i < empty_count; ++i) {
        UnkTileOutline outline;
        fn_7100119f98(&outline, 1);
        outline.field_0x28 = g->field_0x20;
        base::math::CVector2D cell = empties.At(i);
        const base::math::CVector2D start = {g->field_0x18 + cell.x * 100.0f, g->field_0x1c + cell.y * 100.0f};
        base::math::CVector2D corner = start;
        s32 dir = 3;
        do {
            const UnkTileCell next = StepRoundEmpty_7100ca1180(dir, cell);
            const base::math::CVector2D from = cell;
            UnkQueryObj* tile = TileAt(g, next);
            const base::math::CVector2D to = {(f32)next.x, (f32)next.y};
            if (IsWhole(tile)) {
                // Turn left round the corner of this cell.
                switch (dir) {
                case 3:
                    corner = base::math::CVector2D{from.x * 100.0f + g->field_0x18, from.y * 100.0f + g->field_0x1c};
                    corner.x += 100.0f;
                    dir = 2;
                    break;
                case 0:
                    corner = base::math::CVector2D{from.x * 100.0f + g->field_0x18, from.y * 100.0f + g->field_0x1c};
                    dir = 3;
                    break;
                case 1:
                    corner = base::math::CVector2D{from.x * 100.0f + g->field_0x18, from.y * 100.0f + g->field_0x1c};
                    corner.y += 100.0f;
                    dir = 0;
                    break;
                default:
                    corner = base::math::CVector2D{from.x * 100.0f + g->field_0x18, from.y * 100.0f + g->field_0x1c};
                    corner.x += 100.0f;
                    corner.y += 100.0f;
                    dir = 1;
                    break;
                }
                {
                    UnkTilePoint point = {corner.x, corner.y, 0.0f};
                    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                }
            } else {
                const UnkTileCell side = SideCell_7100ca1180(dir, to);
                const base::math::CVector2D beside = {(f32)side.x, (f32)side.y};
                UnkQueryObj* side_tile = TileAt(g, side);
                cell = beside;
                if (IsWhole(side_tile)) {
                    cell = to;
                } else {
                    // Turn right round the corner of the cell moved through.
                    corner = base::math::CVector2D{to.x * 100.0f + g->field_0x18, to.y * 100.0f + g->field_0x1c};
                    switch (dir) {
                    default:
                        corner.x += 100.0f;
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 3;
                        break;
                    case 0:
                        corner.y += 100.0f;
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 1;
                        break;
                    case 1:
                        corner.x += 100.0f;
                        corner.y += 100.0f;
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 2;
                        break;
                    case 3:
                        {
                            UnkTilePoint point = {corner.x, corner.y, 0.0f};
                            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        }
                        dir = 0;
                        break;
                    }
                }
            }
        } while (outline.points.count == 0 || !IsBack(corner, start));
        fn_7100d62d40(g->field_0xd8, &outline);
    }

    if (g->field_0xd0) {
        g->field_0xd0->vf_0x48();
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(g->field_0xd0), 1);
    }
    fn_7100123fb0(&list);
}

// Runs fn_7100c9f904 on every tile of the group (the count read as signed, again for each tile).
void fn_7100c9f904(UnkQueryObj* tile);

template <void (*Update)(UnkQueryObj*)>
static inline void UpdateTiles(UnkTileGroup* self) {
    for (s64 i = 0; i < (s32)self->field_0x40; ++i)
        Update(&self->field_0x48[i]);
}

void fn_7100ca0aec(UnkTileGroup* self) { UpdateTiles<fn_7100c9f904>(self); }

// The same with fn_7100c9fc08 for each tile.
void fn_7100c9fc08(UnkQueryObj* tile);
void fn_7100ca3498(UnkTileGroup* self) { UpdateTiles<fn_7100c9fc08>(self); }

// Keeps `v` while more than 90% of the timer at +0x18/+0x1c of `self` is left and scales it to zero
// after: the fraction run (clamped to 1) is turned into what remains, which counts as all of it
// before the timer starts.
struct UnkTileTimer {
    u8 pad_0x0[0x18];
    f32 duration;
    f32 time;
};

void fn_7100ca0038(UnkTileTimer* self, void* /*unused*/, f32* v) {
    f32 run = self->time / self->duration;
    f32 left = 1.0f - (run > 1.0f ? 1.0f : run);
    if (run <= 0.0f)
        left = 1.0f;
    f32 scale = left > 0.9f ? 1.0f : 0.0f;
    v[0] = v[0] * scale;
    v[1] = v[1] * scale;
    v[2] = v[2] * scale;
}
