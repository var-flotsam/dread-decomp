// UnkTU365 (navmesh::CNavMeshGenerator): creates a region's collider and gives it a polygon collection
// shape holding every outline of the region that is large enough.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

struct UnkList_l289ec0;
struct UnkObj_l289ec0;
struct UnkNameRef_l289ec0;
struct UnkTileOutlines;

// The collider the manager creates.
struct UnkCollider_l2916e8 {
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

static inline UnkCollider_l2916e8* CreateCollider(UnkManager_7100863a8c* manager, void* owner,
                                                  base::global::CStrId name) {
    return reinterpret_cast<UnkCollider_l2916e8*>(fn_7100289ec0(
        reinterpret_cast<UnkList_l289ec0*>(manager), owner, reinterpret_cast<const UnkNameRef_l289ec0*>(&name)));
}

static inline UnkTileOutlines* NewPolygonCollectionShape() {
    void* mem = AllocateObject(0x120, 7);
    fn_7100d62b04(mem);
    return static_cast<UnkTileOutlines*>(mem);
}

// Gives the collider a new, empty polygon collection shape and returns it.
static inline UnkTileOutlines* AttachPolygonCollection(UnkCollider_l2916e8* collider) {
    UnkTileOutlines* shape = NewPolygonCollectionShape();
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(collider),
                       reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    return shape;
}

static inline const base::math::CVector2D& XY(const UnkTilePoint& p) {
    return reinterpret_cast<const base::math::CVector2D&>(p);
}

// An open outline has one edge fewer than it has points.
static inline u32 EdgeCount(const UnkTileOutline* polygon) {
    bool open = reinterpret_cast<const u8&>(polygon->field_0x2c) == 0;
    u32 count = polygon->points.count;
    bool nonempty = count != 0;
    return count - static_cast<u32>(nonempty & open);
}

void fn_71002916e8(UnkNavGenerator_ovb0229* self, u8* region, u8* part, const base::global::CStrId& name,
                   f32 min_size) {
    UnkCollider_l2916e8** out = reinterpret_cast<UnkCollider_l2916e8**>(part);
    *out = CreateCollider(Manager(), self, name);
    UnkTileOutlines* shape = AttachPolygonCollection(*out);

    for (UnkTileOutline& polygon :
         *reinterpret_cast<base::global::CRntVector<UnkTileOutline>*>(region)) {
        if (polygon.field_0x2d)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(&polygon));
        const base::math::CVector2D size = polygon.max - polygon.min;
        if (size.x > min_size && size.y > min_size && EdgeCount(&polygon) >= 3) {
            UnkTileOutline outline;
            for (u64 i = 0; i < EdgeCount(&polygon);) {
                const UnkTilePoint& from = polygon.points.data[i];
                UnkSegment2D edge(XY(from),
                                  XY((polygon.points.count - 1 == i++ ? polygon.points.data[0] : (&from)[1])));
                UnkTilePoint point = {edge.end.x, edge.end.y, 0.0f};
                fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
            }
            fn_7100119f98(&outline, true);
            fn_7100d62e04(shape, &outline);
        }
    }

    (*out)->vf_0x60(true);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(*out), true);
}
