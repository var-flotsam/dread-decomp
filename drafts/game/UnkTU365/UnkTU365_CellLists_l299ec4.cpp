// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): rebuilds the mesh's named vertex lists from
// the spawn points: for each spawn point's polygon shape, the list keyed by its id gets every mesh
// vertex inside (or within one unit of) one of the shape's polygons. Names and layouts are placeholders.
#include <new>
#include "base/UnkCloneRecords.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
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

char* fn_71011267fc();
u32 fn_710027a408(char* p0);

// The mesh's vertex lists by name.
struct UnkVertexLists_l299ec4 {
    base::global::CRntVector<u16>* values;  // 0x0
    CStrId* keys;                           // 0x8
    u32 count;                              // 0x10
    u32 capacity;                           // 0x14
    u32 step;                               // 0x18
    u32 flags;                              // 0x1c
    base::IAllocator* allocator;            // 0x20

    u32 IndexOf(const CStrId& key) const {
        u32 i = 0;
        for (; i < count; ++i)
            if (keys[i].data == key.data)
                break;
        return i;
    }
    // The list of `key`, or the end of the lists when there is none.
    base::global::CRntVector<u16>* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return &values[count];
    }
};

struct UnkMeshView_l299ec4 {
    u8 pad_0x0[0x2e8];
    UnkVertexLists_l299ec4 vertex_lists;  // 0x2e8
};

struct UnkLink_l299ec4 {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
};

struct UnkTargetView_l299ec4 {
    u8 pad_0x0[0x10];
    UnkLink_l299ec4* link;  // 0x10
};

struct UnkSpawnPoint_l299ec4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1b0];
    u8 part[8];  // 0x1b8
};

struct UnkSpawnSlot_l299ec4 {
    u8 pad_0x0[0x10];
    UnkSpawnPoint_l299ec4* component;  // 0x10
};

struct UnkSpawnSlots_l299ec4 {
    UnkSpawnSlot_l299ec4** data;  // 0x0
    u32 count;                    // 0x8
};

struct UnkShapePolygon_l299ec4 {
    u8 pad_0x0[0x48];
};

struct UnkShape_l299ec4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    u8 pad_0x8[0xa0];
    UnkShapePolygon_l299ec4* polygons;  // 0xa8
    u32 polygon_count;                  // 0xb0
};

struct UnkTrackerView_l299ec4 {
    u8 pad_0x0[0x30];
    UnkShape_l299ec4* shape;  // 0x30
};

static inline UnkShape_l299ec4* AsPolygonShape(UnkShape_l299ec4* shape) {
    return shape->GetKind() == 0x10 ? shape : nullptr;
}

static inline bool IsWithin(f32 value, f32 tolerance) {
    return !(value + tolerance < 0.0f) && !(value - tolerance > 0.0f);
}

void fn_7100299ec4(UnkNoArg, UnkMeshView_l299ec4* mesh) {
    UnkVertexLists_l299ec4* lists = &mesh->vertex_lists;
    reinterpret_cast<base::UnkKeyedVecArray<UnkClone_fn_710027e494>*>(lists)->Clear();

    UnkSpawnSlots_l299ec4* slots = reinterpret_cast<UnkSpawnSlots_l299ec4*>(fn_71011267fc());
    UnkSpawnSlot_l299ec4** end = slots->data + slots->count;
    for (UnkSpawnSlot_l299ec4** it = slots->data; it != end; ++it) {
        if (!*it)
            continue;
        UnkSpawnPoint_l299ec4* spawn = (*it)->component;
        if (!spawn)
            continue;
        if (!fn_710009d50c(spawn->refl_GetDynamicClass(), fn_7101123918()))
            continue;
        UnkTargetView_l299ec4* target = reinterpret_cast<UnkTargetView_l299ec4*>(
            *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(spawn->part)));
        if (!target)
            continue;
        UnkLink_l299ec4* link = target->link;
        if (!link)
            continue;
        if (lists->Find(link->id) != &lists->values[lists->count])
            continue;

        base::IAllocator* allocator = GetDefaultAllocator();
        if (lists->count == lists->capacity)
            fn_710027ee38(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(lists), lists->step + lists->count);
        new (&lists->keys[lists->count]) CStrId(link->id);
        base::global::CRntVector<u16>* added = &lists->values[lists->count];
        added->data = nullptr;
        added->count = 0;
        added->capacity = 0;
        added->step = 10;
        added->grow_on_access = true;
        added->flags = 0xf;
        added->allocator = allocator;
        ++lists->count;
        base::global::CRntVector<u16>* list = &lists->values[lists->IndexOf(link->id)];

        UnkTrackerView_l299ec4* tracker = reinterpret_cast<UnkTrackerView_l299ec4*>(fn_710028aca8(link));
        if (!tracker)
            continue;
        UnkShape_l299ec4* shape = AsPolygonShape(tracker->shape);
        if (!shape || shape->polygon_count == 0)
            continue;

        UnkShapePolygon_l299ec4* polygon = shape->polygons;
        UnkShapePolygon_l299ec4* polygons_end = polygon + shape->polygon_count;
        for (; polygon != polygons_end; ++polygon) {
            for (u32 v = 0; v < (u16)fn_710027a408(reinterpret_cast<char*>(mesh)); ++v) {
                CVector2D point = *reinterpret_cast<const CVector2D*>(
                    CNavMesh_GetVertex(reinterpret_cast<UnkNavMesh*>(mesh), v));
                if (!fn_7100116de0(reinterpret_cast<UnkEntry*>(polygon), &point, 1, 1, 1.0f)) {
                    s32 edge = -1;
                    f32 t = -1.0f;
                    CVector2D closest = {0.0f, 0.0f};
                    f32 distance = 3.4028235e38f;
                    fn_7100117f98(reinterpret_cast<const UnkPolygon2D*>(polygon), &point, &edge, &t, &closest,
                                  &distance, false, UnkPointFilter(), UnkEdgeVisitor());
                    if (!IsWithin(distance, 1.0f))
                        continue;
                }
                list->PushBack(v);
            }
        }
    }
}
