// Unit 2563 (CMinimapData): makes the outline records of the scenario's collision containers (one keyed array
// per container, one record per solid collider): each collider's polygons or box, moved to its place, snapped to the
// map's cells and flattened to one height, then their 2D bounds.

#include <new>
#include <type_traits>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CCollisionComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CGoliathXBurstProjectionBombMovement.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkMat4f.h"
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU367.h"
#include "game/UnkTU54.h"
#include "game/UnkTU83.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkNavRefreshList;
UnkCentralUnitList* fn_7100751608();
struct UnkRecord60_7100e5493c;
struct UnkIdPairArrayMap;
void fn_7100e5854c(UnkIdPairArrayMap* self, u32 capacity);
UnkRecord60_7100e5493c* fn_7100e44e70(void* self, const u32* key);
UnkPoint2D_d52bd0 fn_7100d5e52c(const UnkBoxShape_d52bd0* box);

// A vector that frees its storage when destroyed.
template <class T>
struct UnkOwnedVector_le3f62c : CRntVector<T> {
    explicit UnkOwnedVector_le3f62c(u32 flags) : CRntVector<T>(flags) {}
    ~UnkOwnedVector_le3f62c() { this->Free(); }
};

struct UnkVertices_le3f62c : UnkOwnedVector_le3f62c<Vector3> {
    using UnkOwnedVector_le3f62c::UnkOwnedVector_le3f62c;

    Vector3& At(u32 index) { return *reinterpret_cast<Vector3*>(fn_71000cc374(this, index)); }

    void CopyFrom(const UnkVertices_le3f62c& other) {
        Clear();
        Reserve(other.capacity);
        for (const Vector3& v : other)
            fn_710058c768(reinterpret_cast<UnkPushedVector*>(this), reinterpret_cast<const UnkValues3*>(&v));
    }
};

// Copies `vertices` over the record's own, which are its first member.
inline void CopyVertices_le3f62c(UnkRecord60_7100e5493c* record, const UnkVertices_le3f62c& vertices) {
    if (record == reinterpret_cast<const UnkRecord60_7100e5493c*>(&vertices))
        return;
    reinterpret_cast<UnkVertices_le3f62c*>(record)->CopyFrom(vertices);
}

struct UnkIndices_le3f62c : UnkOwnedVector_le3f62c<u16> {
    using UnkOwnedVector_le3f62c::UnkOwnedVector_le3f62c;

    UnkIndices_le3f62c& operator=(const UnkIndices_le3f62c& other) {
        CRntVector<u16>::operator=(other);
        return *this;
    }
};

inline CVector2D Min_le3f62c(const CVector2D& a, const CVector2D& b) {
    return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y};
}

inline CVector2D Max_le3f62c(const CVector2D& a, const CVector2D& b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y};
}

inline void Splat_le3f62c(CVector2D& out, const f32& value) {
    out.x = value;
    out.y = value;
}

struct UnkGeometry_le3f62c {
    UnkVertices_le3f62c vertices;  // 0x0
    UnkIndices_le3f62c indices;    // 0x28
    CVector2D min;                 // 0x50
    CVector2D max;                 // 0x58

    void UpdateBounds() {
        Splat_le3f62c(min, __FLT_MAX__);
        max = {-__FLT_MAX__, -__FLT_MAX__};
        for (const Vector3& v : vertices) {
            CVector2D p;
            fn_710007b430(&p, reinterpret_cast<const CVector3D*>(&v));
            min = Min_le3f62c(min, p);
            max = Max_le3f62c(max, p);
        }
    }
};
static_assert(sizeof(UnkGeometry_le3f62c) == 0x60, "UnkGeometry_le3f62c layout");

inline bool IsEmpty_le3f62c(const CRntVector<Vector3>& v) { return v.count == 0; }

// The records of one container, keyed by collider; empty at first.
struct UnkGeometryMap_le3f62c {
    UnkGeometry_le3f62c* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkGeometryMap_le3f62c()
        : values(nullptr), keys(nullptr), count(0), capacity(0), step(10), flags(14),
          allocator(GetDefaultAllocator()) {}
    UnkGeometryMap_le3f62c(UnkGeometryMap_le3f62c&& other)
        : values(other.values), keys(other.keys), count(other.count), capacity(other.capacity), step(other.step),
          flags(other.flags), allocator(other.allocator) {
        other.values = nullptr;
        other.keys = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
};

// The containers' maps, keyed by their owner's id.
struct UnkGeometryMaps_le3f62c {
    UnkGeometryMap_le3f62c* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    UnkGeometryMap_le3f62c& Add(const CStrId& key, UnkGeometryMap_le3f62c&& value) {
        if (count == capacity)
            fn_7100e5854c(reinterpret_cast<UnkIdPairArrayMap*>(this), step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) UnkGeometryMap_le3f62c(static_cast<UnkGeometryMap_le3f62c&&>(value));
        ++count;
        return count ? *(values + count - 1) : *values;
    }
};

struct UnkMinimapData_le3f62c {
    u8 pad_0x0[0x6000];
    UnkGeometryMaps_le3f62c outlines;  // 0x6000
};

struct UnkActor_le3f62c {
    u8 pad_0x0[0x30];
    CStrId id;                       // 0x30
    base::math::Matrix44 transform;  // 0x38
};

struct UnkComponent_le3f62c {
    u8 pad_0x0[0x18];
    UnkActor_le3f62c* owner;  // 0x18
};

struct UnkColliderShape_le3f62c {
    enum Kind { kBox = 4, kPolygons = 0x10 };

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual Vector3 GetPosition();
    u8 pad_0x8[0xa0];
    u8 polygons[1];  // 0xa8
};

struct UnkCollider_le3f62c {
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
    virtual u32 GetLayers();
    u8 pad_0x8[0x10];
    u32 id;  // 0x18
    u8 pad_0x1c[0x158 - 0x1c];
    UnkColliderShape_le3f62c* shape;  // 0x158
};

struct UnkColliders_le3f62c : UnkComponent_le3f62c {
    u8 pad_0x20[0x28];
    void* records;     // 0x48
    u32 record_count;  // 0x50

    UnkCollider_le3f62c* Get(u32 index) {
        return reinterpret_cast<UnkCollider_le3f62c*>(
            fn_710086420c(reinterpret_cast<UnkPowerBombColliders_ovb0127*>(this), index));
    }
};

// CRntVector with its elements kept as bytes: only the accessors know their type. (The original keeps one copy of the
// old array through a growth; with an array of typed pointers the compiler makes two.)
struct UnkCollidersList_le3f62c
    : UnkOwnedVector_le3f62c<std::aligned_storage_t<sizeof(UnkColliders_le3f62c*), alignof(UnkColliders_le3f62c*)>> {
    using UnkOwnedVector_le3f62c::UnkOwnedVector_le3f62c;

    UnkColliders_le3f62c** begin() { return reinterpret_cast<UnkColliders_le3f62c**>(data); }
    UnkColliders_le3f62c** end() { return reinterpret_cast<UnkColliders_le3f62c**>(data + count); }

    UnkColliders_le3f62c*& operator[](u32 i) { return reinterpret_cast<UnkColliders_le3f62c*&>(data[i]); }

    void Add(UnkColliders_le3f62c* const& colliders) {
        PushBackCopy(reinterpret_cast<const value_type&>(colliders));
    }
    bool Contains(UnkColliders_le3f62c* colliders) {
        for (u32 i = 0; i < count; ++i)
            if ((*this)[i] == colliders)
                return true;
        return false;
    }
};

// The scenario's components of one class.
struct UnkComponentList_le3f62c : UnkCentralUnitList {
    UnkCentralUnitEntry** begin() const { return data; }
    UnkCentralUnitEntry** end() const { return data + count; }
};

inline UnkColliders_le3f62c* CollidersOf_le3f62c(UnkComponent_le3f62c* component) {
    return static_cast<UnkColliders_le3f62c*>(fn_710043acb4(component->owner));
}

inline Vector3 Flat_le3f62c(const UnkPoint2D_d52bd0& point) { return Vector3(point.x, point.y, 0.0f); }

inline Vector3 Sum_le3f62c(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

inline Vector3 Place_le3f62c(UnkActor_le3f62c* actor, const Vector3& point) {
    return TransformPointByMatrixWithPerspectiveDivide(
        reinterpret_cast<const UnkMat4f*>(&fn_710002614c(&actor->transform)), &point);
}

// `v` rounded to a whole number of cells.
inline f32 Snap_le3f62c(f32 v, f32 cell) {
    f32 cells = v / cell;
    return cell * (f32)(s32)(cells + (cells > 0.0f ? 0.5f : -0.5f));
}

void fn_7100e3f62c(UnkMinimapData_le3f62c* self) {
    constexpr u32 kSolidLayers = 0x25b;
    constexpr f32 kHeight = 500.0f;

    UnkCollidersList_le3f62c containers(0xf);
    for (UnkCentralUnitEntry* entry : *reinterpret_cast<UnkComponentList_le3f62c*>(fn_71009c0ba4())) {
        auto* component = reinterpret_cast<UnkComponent_le3f62c*>(entry ? entry->object : nullptr);
        // Doors and electric lights have records of their own.
        if (fn_71002af860(reinterpret_cast<UnkWeakTarget*>(component->owner)) || fn_71007cfcb0(component->owner))
            continue;
        if (UnkColliders_le3f62c* colliders = CollidersOf_le3f62c(component))
            containers.Add(colliders);
    }
    for (UnkCentralUnitEntry* entry : *static_cast<UnkComponentList_le3f62c*>(fn_7100751608())) {
        auto* component = reinterpret_cast<UnkComponent_le3f62c*>(entry->object);
        UnkColliders_le3f62c* colliders = CollidersOf_le3f62c(component);
        if (colliders && !containers.Contains(colliders))
            containers.Add(colliders);
    }

    UnkVertices_le3f62c vertices(0xf);
    vertices.Reserve(100);
    UnkIndices_le3f62c indices(0xf);
    indices.Reserve(200);

    for (UnkColliders_le3f62c* colliders : containers) {
        UnkActor_le3f62c* actor = colliders->owner;
        void* records = &self->outlines.Add(actor->id, UnkGeometryMap_le3f62c());
        for (u32 i = 0; i < colliders->record_count; ++i) {
            UnkCollider_le3f62c* collider = colliders->Get(i);
            if (!(collider->GetLayers() & kSolidLayers))
                continue;
            vertices.Clear();
            indices.Clear();
            UnkColliderShape_le3f62c* shape = collider->shape;
            if (!shape)
                continue;

            Vector3 position = shape->GetPosition();
            if (shape->GetKind() == UnkColliderShape_le3f62c::kPolygons) {
                fn_7100131020(shape->polygons, reinterpret_cast<UnkBoundsRec_b0223*>(&vertices), &indices, true);
                u32 count = vertices.count;
                for (u32 j = 0; j < count; ++j) {
                    Vector3 placed = Place_le3f62c(actor, Sum_le3f62c(position, vertices.At(j)));
                    vertices.At(j) = Vector3(Snap_le3f62c(placed.x, g_unk_710164be30),
                                             Snap_le3f62c(placed.y, g_unk_710164be30), kHeight);
                }
            } else if (shape->GetKind() == UnkColliderShape_le3f62c::kBox) {
                auto* box = reinterpret_cast<const UnkBoxShape_d52bd0*>(shape);
                u16 first = vertices.count;
                indices.PushBackCopy(first);
                indices.PushBackCopy(first + 3);
                indices.PushBackCopy(first + 1);
                indices.PushBackCopy(first + 1);
                indices.PushBackCopy(first + 3);
                indices.PushBackCopy(first + 2);

                Vector3 max = Place_le3f62c(actor, Sum_le3f62c(Flat_le3f62c(fn_7100d5e52c(box)), position));
                Vector3 min = Place_le3f62c(actor, Sum_le3f62c(Flat_le3f62c(fn_7100d5e540(box)), position));
                vertices.PushBackCopy(Vector3(min.x, max.y, kHeight));
                vertices.PushBackCopy(Vector3(max.x, max.y, kHeight));
                vertices.PushBackCopy(Vector3(max.x, min.y, kHeight));
                vertices.PushBackCopy(Vector3(min.x, min.y, kHeight));
            }

            if (!IsEmpty_le3f62c(vertices)) {
                UnkRecord60_7100e5493c* added = fn_7100e44e70(records, &collider->id);
                CopyVertices_le3f62c(added, vertices);
                auto* record = reinterpret_cast<UnkGeometry_le3f62c*>(added);
                record->indices = indices;
                record->UpdateBounds();
            }
        }
    }
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
