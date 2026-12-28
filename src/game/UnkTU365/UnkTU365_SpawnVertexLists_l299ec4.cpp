// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): rebuilds the mesh's named vertex lists from
// the spawn points: for each spawn point's polygon shape, the list keyed by its id gets every mesh
// vertex inside (or within one unit of) one of the shape's polygons.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkCloneRecords.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor_l28a764.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkClone_fn_710027e494;
extern template void base::UnkKeyedVecArray<UnkClone_fn_710027e494>::Clear();

struct UnkOwnedList;
template <class V>
struct UnkIdMap;
void fn_710027ee38(UnkIdMap<UnkOwnedList>* self, u32 capacity);

u32 fn_710027a408(char* p0);

using UnkVertexList_l299ec4 = base::global::CRntVector<u16>;
using UnkVertexLists_l299ec4 = base::global::CRntSmallDictionary<CStrId, UnkVertexList_l299ec4>;

struct UnkMeshView_l299ec4 {
    u8 pad_0x0[0x2e8];
    UnkVertexLists_l299ec4 vertex_lists;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkMeshView_l299ec4, vertex_lists) == 0x2e8, "UnkMeshView_l299ec4 layout");

struct UnkNamed_l299ec4 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkShapePolygon_l299ec4 {
    u8 pad_0x0[0x48];
};

struct UnkShape_l299ec4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkShapePolygon_l299ec4* polygons;  // 0xa8
    u32 polygon_count;                  // 0xb0

    UnkShapePolygon_l299ec4* begin() { return polygons; }
    UnkShapePolygon_l299ec4* end() { return polygons + polygon_count; }
};
static_assert(__builtin_offsetof(UnkShape_l299ec4, polygons) == 0xa8, "UnkShape_l299ec4 layout");

struct UnkTrackerView_l299ec4 {
    u8 pad_0x0[0x30];
    UnkShape_l299ec4* shape;  // 0x30
};

static inline bool IsSpawnPoint_l299ec4(UnkActor_l28a764* actor) {
    const base::reflection::CType* type =
        reinterpret_cast<base::reflection::ReflectedObject*>(actor)->refl_GetDynamicClass();
    return fn_710009d50c(type, fn_7101123918());
}

static inline u16 VertexCount_l299ec4(UnkNavMesh* mesh) {
    return fn_710027a408(reinterpret_cast<char*>(mesh));
}

// Adds `list` under `name` at the end.
static inline void AddList_l299ec4(UnkVertexLists_l299ec4& lists, const CStrId& name, UnkVertexList_l299ec4&& list) {
    if (lists.count == lists.capacity)
        fn_710027ee38(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&lists), lists.step + lists.count);
    new (&lists.keys[lists.count]) CStrId(name);
    new (&lists.values[lists.count]) UnkVertexList_l299ec4(static_cast<UnkVertexList_l299ec4&&>(list));
    ++lists.count;
}

void fn_7100299ec4(UnkNoArg, UnkNavMesh* mesh) {
    UnkVertexLists_l299ec4& lists = reinterpret_cast<UnkMeshView_l299ec4*>(mesh)->vertex_lists;
    reinterpret_cast<base::UnkKeyedVecArray<UnkClone_fn_710027e494>*>(&lists)->Clear();

    for (UnkActorEntry_l28a764* entry : *fn_71011267fc()) {
        UnkActor_l28a764* actor = entry ? entry->actor : nullptr;
        if (!actor || !IsSpawnPoint_l299ec4(actor))
            continue;
        UnkNamed_l299ec4* target = reinterpret_cast<UnkNamed_l299ec4*>(actor->Target());
        if (!target || lists.Find(target->name) != lists.End())
            continue;
        AddList_l299ec4(lists, target->name, UnkVertexList_l299ec4(0xf));
        UnkVertexList_l299ec4* list = lists.Find(target->name);

        UnkTrackerView_l299ec4* tracker = reinterpret_cast<UnkTrackerView_l299ec4*>(fn_710028aca8(target));
        if (!tracker)
            continue;
        UnkShape_l299ec4* shape = tracker->shape;
        u32 kind = shape->GetKind();
        if (!shape || kind != 16)
            continue;
        for (UnkShapePolygon_l299ec4& polygon : *shape) {
            for (u32 i = 0; i < VertexCount_l299ec4(mesh); ++i) {
                const CVector2D* vertex =
                    reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, i));
                CVector2D point = {vertex->x, vertex->y};
                if (fn_7100116de0(reinterpret_cast<UnkEntry*>(&polygon), &point, true, true, 1.0f)) {
                    list->PushBackCopy(i);
                } else {
                    s32 edge = -1;
                    f32 t = -1.0f;
                    CVector2D closest = {0.0f, 0.0f};
                    f32 distance = 3.4028235e38f;
                    fn_7100117f98(reinterpret_cast<const UnkPolygon2D*>(&polygon), &point, &edge, &t, &closest,
                                  &distance, false, UnkPointFilter(), UnkEdgeVisitor());
                    if (distance + 1.0f >= 0.0f && distance - 1.0f <= 0.0f)
                        list->PushBackCopy(i);
                }
            }
        }
    }
}
