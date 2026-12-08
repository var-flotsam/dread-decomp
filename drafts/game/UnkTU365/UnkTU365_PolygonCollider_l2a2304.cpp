// UnkTU365 (navmesh::CNavMeshGenerator): creates a collider for an outline and gives it a polygon
// collection shape built from the outline's edges when the outline is larger than a minimum size.
// Names and layouts are placeholders.
#include "types.h"
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"

struct UnkList_l289ec0;
struct UnkObj_l289ec0;
struct UnkNameRef_l289ec0;
struct UnkTileOutlines;

UnkObj_l289ec0* fn_7100289ec0(UnkList_l289ec0* self, void* owner, const UnkNameRef_l289ec0* ref);
void fn_7100d62e04(UnkTileOutlines* self, UnkTileOutline* outline);

// The collider the manager creates.
struct UnkCollider_l2a2304 {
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
    virtual void vf_0x60(bool flag);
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

static inline UnkCollider_l2a2304* CreateCollider(UnkManager_7100863a8c* manager, void* owner, const base::global::CStrId& name) {
    return reinterpret_cast<UnkCollider_l2a2304*>(fn_7100289ec0(reinterpret_cast<UnkList_l289ec0*>(manager), owner, reinterpret_cast<const UnkNameRef_l289ec0*>(&name)));
}

static inline UnkTileOutlines* NewPolygonCollectionShape() {
    void* mem = AllocateObject(0x120, 7);
    fn_7100d62b04(mem);
    return static_cast<UnkTileOutlines*>(mem);
}

// Gives the collider a new, empty polygon collection shape and returns it.
static inline UnkTileOutlines* AttachPolygonCollection(UnkCollider_l2a2304* collider) {
    UnkTileOutlines* shape = NewPolygonCollectionShape();
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(collider), reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    return shape;
}

static inline const base::math::CVector2D& XY(const UnkTilePoint& p) {
    return reinterpret_cast<const base::math::CVector2D&>(p);
}

// An open outline has one edge fewer than it has points.
static inline u32 EdgeCount(const UnkTileOutline* polygon) {
    u32 open = polygon->field_0x2c ? 0 : 1;
    u32 count = polygon->points.count;
    u32 nonempty = count != 0 ? 1 : 0;
    return count - (nonempty & open);
}

void fn_71002a2304(void* owner, UnkTileOutline* polygon, UnkCollider_l2a2304** out, const base::global::CStrId& name, f32 min_size) {
    *out = CreateCollider(Manager(), owner, base::global::CStrId(name));
    UnkTileOutlines* shape = AttachPolygonCollection(*out);

    if (polygon->field_0x2d)
        fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(polygon));
    if (polygon->max.x - polygon->min.x > min_size && polygon->max.y - polygon->min.y > min_size) {
        UnkTileOutline outline;
        for (u64 i = 0; i < EdgeCount(polygon); ++i) {
            const UnkTilePoint& from = polygon->points.data[i];
            const UnkTilePoint& to = i == polygon->points.count - 1 ? polygon->points.data[0] : (&from)[1];
            UnkSegment2D edge(XY(from), XY(to));
            UnkTilePoint point = {edge.end.x, edge.end.y, 0.0f};
            fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
        }
        fn_7100119f98(&outline, true);
        fn_7100d62e04(shape, &outline);
    }

    (*out)->vf_0x60(true);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(*out), true);
}
