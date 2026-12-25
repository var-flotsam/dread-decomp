// CChozoZombieXSpawnPointComponent (unit 1528): starts the spawn point. Creates its three models (the middle and
// both ends of the ground it covers), finds that ground along the navigation mesh, places the models over it and
// marks the collision edges under it, keeping the old marks for the reset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include <new>
#include <utility>

#include "base/FixedVector.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/SyncSourceSettingsAndApplyBSphereRadius.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkScaledRecord.h"
#include "game/UnkTU109.h"
#include "game/UnkTU127.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU308.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkSphere;

// The paths of the models: the middle's, then the ends'.
__attribute__((visibility("hidden"))) extern const CFilePathStrId g_unk_7172744c80[2];

// ---- The models ----

struct UnkModelSlots_ovb0032;

// The model the updater loaded: its render item at +8 and its slot table at +0x138.
struct UnkModel_ovb0032 {
    u8 pad_0x0[0x8];
    u8 item[0x130];  // 0x8
    UnkModelSlots_ovb0032* slots;  // 0x138
};

// A model's render item.
struct UnkModelItem_la180e4 {
    u8 pad_0x0[0x18];
    u8 shape[0x18];       // 0x18
    Transform transform;  // 0x30
};

static inline UnkModelItem_la180e4* Item(UnkModel_ovb0032* model) {
    return reinterpret_cast<UnkModelItem_la180e4*>(model->item);
}

static inline UnkModel_ovb0032* CreateModel(const CFilePathStrId& path) {
    UnkRenderManager* render = g_unk_7101d47300;
    UnkModel_ovb0032* created = nullptr;
    fn_71006cae2c(render->field_0x218, path, reinterpret_cast<UnkModel**>(&created), &g_empty_str_id);
    fn_7100219ae0(render, created ? reinterpret_cast<UnkSceneNode*>(created->item) : nullptr, 0);
    return created;
}

static inline void SetScale(UnkModel_ovb0032* model, const Vector3& scale) {
    fn_71001435f0(reinterpret_cast<UnkModel*>(model), &scale);
}

static inline void SetAngle(UnkModel_ovb0032* model, const Vector3& angle) {
    fn_71001435b4(model, &angle);
}

// The sphere a model is culled by.
struct UnkModelBounds_la180e4 {
    UnkScaledRecord sphere;

    UnkModelBounds_la180e4(const Vector3& center, f32 radius) {
        fn_710021688c(radius, &sphere, reinterpret_cast<const u32*>(&center));
    }
    ~UnkModelBounds_la180e4() { fn_7100216934(reinterpret_cast<char*>(&sphere)); }
};

static inline void SetBounds(UnkModel_ovb0032* model, const UnkModelBounds_la180e4& bounds) {
    fn_710020dd0c(Item(model)->shape, reinterpret_cast<const UnkSphere*>(&bounds.sphere));
}

// ---- The ground ----

// The points that start no edge: the last one, unless the polygon is closed.
static inline u32 OpenEnd(const UnkPolygon2D& polygon) {
    bool open = polygon.closed == 0;
    return (polygon.count != 0) & open;
}

static inline u32 EdgeCount(const UnkPolygon2D& polygon) {
    return polygon.count - OpenEnd(polygon);
}

static inline u32 NextEdge(const UnkPolygon2D& polygon, u32 edge) {
    return edge == EdgeCount(polygon) - 1 ? 0 : edge + 1;
}

static inline bool HasNextEdge(const UnkPolygon2D& polygon, u32 edge) {
    return polygon.closed || edge < EdgeCount(polygon) - 1;
}

// A 4-byte element whose out-of-line destructor is empty.
struct UnkPathKey_la180e4 {
    u32 value;
    ~UnkPathKey_la180e4() { fn_71002874dc(this); }
};

// A vector that frees its elements with itself.
template <class T>
struct UnkOwnedVector_la180e4 : CRntVector<T> {
    explicit UnkOwnedVector_la180e4(u32 flags) : CRntVector<T>(flags) {}
    ~UnkOwnedVector_la180e4() { this->Free(); }
};

// The path found: a polygon of the points walked, the sides they are on, and the cells passed.
struct UnkPathState_la180e4 {
    UnkOwnedVector_la180e4<UnkPolygonVertex> vertices{7};
    u32 field_0x28 = 0;
    bool closed = false;
    bool box_dirty = true;
    CVector2D box_min{FLT_MAX, FLT_MAX};
    CVector2D box_max{-FLT_MAX, -FLT_MAX};
    u32 field_0x40 = 0;
    UnkOwnedVector_la180e4<u32> field_0x48{0xf};
    UnkOwnedVector_la180e4<UnkPathKey_la180e4> keys{0xf};  // 0x70
    base::FixedVector<u16, 0x800> passed;      // 0x98
    UnkNavMesh* navmesh = nullptr;             // 0x10a0

    const UnkPolygon2D& Polygon() const { return reinterpret_cast<const UnkPolygon2D&>(*this); }
};
static_assert(__builtin_offsetof(UnkPathState_la180e4, navmesh) == 0x10a0, "layout");

struct UnkPathPair_la180e4 {
    u64 first;
    u64 second;
};

// What the path is asked for.
struct UnkPathRequest_la180e4 {
    CStrId name;
    f32 field_0x8;
    f32 forward_limit;   // 0xc
    f32 backward_limit;  // 0x10
    bool field_0x14;
    u32 layer;        // 0x18
    Transform xform;  // 0x1c
    f32 speed;        // 0x78
    CVector2D widths;  // 0x7c
    u32 sides;         // 0x84
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;
    bool field_0x94;
    bool field_0x95;
    f32 field_0x98;
    u8 field_0x9c;
    void* link;   // 0xa0
    void* group;  // 0xa8
    u8 field_0xb0;
    u32 field_0xb4;
    UnkPathPair_la180e4 field_0xb8;
    u32 field_0xc8;
    u32 field_0xcc;

    UnkPathRequest_la180e4(const CStrId& name_, const Transform& xform_, void* link_)
        : name(name_), field_0x8(0.9f), forward_limit(20000.0f), backward_limit(20000.0f), field_0x14(true), layer(0),
          xform(xform_), speed(0.0f), widths{0.0f, 0.0f}, sides(0), field_0x88(0.0f), field_0x8c(0.0f),
          field_0x90(-1.0f), field_0x94(false), field_0x95(false), field_0x98(-1.0f), field_0x9c(0), link(link_),
          group(nullptr), field_0xb0(0), field_0xb4(0), field_0xb8{0, 0}, field_0xc8(0), field_0xcc(2) {}
};
static_assert(__builtin_offsetof(UnkPathRequest_la180e4, link) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkPathRequest_la180e4, field_0xcc) == 0xcc, "layout");

struct UnkPathRequest_l0fab58;
struct UnkPathState_l0fab58;
bool fn_71010fb43c(UnkPathRequest_l0fab58* request, UnkPathState_l0fab58* path, u32* forward_end, u32* backward_end,
                   bool* in_air);

// The navigation mesh's smart links: values of 0x28 bytes and their keys.
struct UnkSmartLink_la180e4 {
    u8 data[0x28];
};

struct UnkSmartLinkMesh_la180e4 {
    u8 pad_0x0[0x2e8];
    UnkSmartLink_la180e4* values;  // 0x2e8
    void** keys;                   // 0x2f0
    u32 count;                     // 0x2f8

    UnkSmartLink_la180e4* Find(void* const& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
};

struct UnkSmartLinkOwner_la180e4 {
    u8 pad_0x0[0x30];
    void* key;
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The smart link of what `part` refers to, or null.
static inline UnkSmartLink_la180e4* FindSmartLink(UnkBreakablePart* part) {
    auto* mesh = reinterpret_cast<UnkSmartLinkMesh_la180e4*>(NavMeshManager()->navmesh);
    if (!mesh)
        return nullptr;
    UnkBreakableTarget* target = *fn_71002a76a4(part);
    if (!target || !target->field_0x10)
        return nullptr;
    UnkSmartLink_la180e4* found = mesh->Find(static_cast<UnkSmartLinkOwner_la180e4*>(target->field_0x10)->key);
    return found == mesh->values + mesh->count ? nullptr : found;
}

// ---- The collision query under the path ----

// A shape in the collision tree; type 0x10 is a set of polygons.
struct UnkHitShape_la180e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    u8 pad_0x8[0xa0];
    u8 polygons[0x8];  // 0xa8
};

struct UnkHitCollider_la180e4 {
    u8 pad_0x0[0x158];
    UnkHitShape_la180e4* shape;
};

struct UnkHitObject_la180e4 : base::RefCounted {
    UnkHitCollider_la180e4* target;  // 0x10
};

struct UnkHitRef_la180e4 {
    UnkHitObject_la180e4* ptr;

    UnkHitRef_la180e4() : ptr(nullptr) {}
    ~UnkHitRef_la180e4() {
        if (UnkHitObject_la180e4* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCollisionHit_la180e4 {
    UnkHitRef_la180e4 object;
    UnkHitRef_la180e4 field_0x8;
    s32 id;  // the polygon in the high half, its edge in the low
    CVector3D point;  // 0x14
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_la180e4()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}

    UnkHitCollider_la180e4* Collider() const { return object.ptr ? object.ptr->target : nullptr; }
};
static_assert(sizeof(UnkCollisionHit_la180e4) == 0x48, "UnkCollisionHit_la180e4 layout");

// The query's callback object: the closest hit so far and the line's origin.
struct UnkHitQuery_la180e4 {
    void** vtable;
    UnkCollisionHit_la180e4 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkHitQuery_la180e4(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkHitQuery_la180e4() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitLine_la180e4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitLine_la180e4(const CVector2D& s, const CVector2D& e) : start{s.x, s.y}, end{e.x, e.y}, delta(e - s) {}
};

// ---- The spawn point ----

struct UnkSpawnOwner_la180e4 {
    u8 pad_0x0[0x30];
    CStrId name;          // 0x30
    Transform transform;  // 0x38
};

// An edge's index and the value its mark replaced.
using UnkSavedEdge = std::pair<u32, u32>;

struct UnkSpawnPoint_la180e4 {
    u8 pad_0x0[0x30];
    UnkSpawnOwner_la180e4* owner;  // 0x30
    u8 pad_0x38[0x1b8 - 0x38];
    u8 part[0x200];                    // 0x1b8
    UnkPolygon2D* polygon;             // 0x3b8
    UnkModel_ovb0032* models[3];       // 0x3c0
    CRntVector<UnkSavedEdge> saved;    // 0x3d8
    bool visible;                      // 0x400

    void ShowModels(bool show) {
        fn_71001436a0(reinterpret_cast<UnkModel*>(models[0]), show);
        fn_71001436a0(reinterpret_cast<UnkModel*>(models[1]), show);
        fn_71001436a0(reinterpret_cast<UnkModel*>(models[2]), show);
        fn_710014364c(reinterpret_cast<UnkModel*>(models[0]), show);
        fn_710014364c(reinterpret_cast<UnkModel*>(models[1]), show);
        fn_710014364c(reinterpret_cast<UnkModel*>(models[2]), show);
    }

    // Turns a model about its upright axis.
    void TurnModel(u32 index, f32 angle) {
        const Vector3 current = Item(models[index])->transform.GetAngle();
        SetAngle(models[index], Vector3(current.x, current.y + angle, current.z));
    }
};
static_assert(__builtin_offsetof(UnkSpawnPoint_la180e4, saved) == 0x3d8, "layout");
static_assert(__builtin_offsetof(UnkSpawnPoint_la180e4, visible) == 0x400, "layout");

// Copies the vector word by word, as base::math::Vector3's assignment does.
static inline void Copy(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32&>(to.x) = reinterpret_cast<const a_u32&>(from.x);
    reinterpret_cast<a_u32&>(to.y) = reinterpret_cast<const a_u32&>(from.y);
}

// What an edge is marked with: the last word of the vertex it starts at.
static inline u32& EdgeMark(const UnkPolygon2D* polygon, u32 edge) {
    return reinterpret_cast<u32&>(polygon->vertices[edge].field_0x8);
}

static const u32 kSpawnMark = 0xd;

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

void fn_7100a180e4(UnkSpawnPoint_la180e4* self) {
    fn_710112b7c4(reinterpret_cast<CSpawnPointComponent*>(self));

    self->models[0] = CreateModel(g_unk_7172744c80[0]);
    self->models[1] = CreateModel(g_unk_7172744c80[1]);
    self->models[2] = CreateModel(g_unk_7172744c80[1]);
    self->ShowModels(false);
    self->saved.Clear();

    UnkPathState_la180e4 path;
    self->polygon = nullptr;
    UnkSmartLink_la180e4* link = FindSmartLink(reinterpret_cast<UnkBreakablePart*>(self->part));
    UnkSpawnOwner_la180e4* owner = self->owner;
    UnkPathRequest_la180e4 request(owner->name, owner->transform.GetMatrix(), link);
    u32 forward_end;
    u32 backward_end;
    bool in_air = false;
    fn_71010fb43c(reinterpret_cast<UnkPathRequest_l0fab58*>(&request), reinterpret_cast<UnkPathState_l0fab58*>(&path),
                  &forward_end, &backward_end, &in_air);

    const UnkPolygon2D& ground = path.Polygon();
    if (EdgeCount(ground) != 0) {
        CVector2D start;
        Copy(start, ground.Edge(0).start);
        CVector2D end;
        Copy(end, ground.Edge(EdgeCount(ground) - 1).end);
        f32 width = end.x - start.x;

        Vector3 middle(end.x - width * 0.5f, end.y, 0.0f);
        fn_7100143578(self->models[0], &middle);
        SetScale(self->models[0], Vector3(1.0f, 1.0f, (width - 300.0f) / 100.0f));
        self->TurnModel(0, 1.57079637f);
        SetBounds(self->models[0], UnkModelBounds_la180e4(middle, 42000.0f));

        Vector3 left(start.x + 100.0f, start.y, 0.0f);
        fn_7100143578(self->models[1], &left);
        self->TurnModel(1, -1.57079637f);
        SetBounds(self->models[0], UnkModelBounds_la180e4(left, 42000.0f));

        Vector3 right(end.x - 100.0f, end.y, 0.0f);
        fn_7100143578(self->models[2], &right);
        self->TurnModel(2, 1.57079637f);
        SetBounds(self->models[0], UnkModelBounds_la180e4(right, 42000.0f));

        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        UnkHitLine_la180e4 line(start + CVector2D{0.0f, 10.0f}, start - CVector2D{0.0f, 20.0f});
        UnkHitQuery_la180e4 query(CVector3D{line.start.x, line.start.y, 0.0f});
        if (fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&line), &query, 2) && query.hit.Collider()) {
            UnkHitShape_la180e4* shape = query.hit.Collider()->shape;
            UnkHitShape_la180e4* polygons = shape->GetType() == 0x10 ? shape : nullptr;
            if (polygons) {
                self->polygon = reinterpret_cast<UnkPolygon2D*>(
                    ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), query.hit.id));
                u32 first = query.hit.id & 0xffff;
                self->saved.EmplaceBack(UnkSavedEdge(first, EdgeMark(self->polygon, first)));
                EdgeMark(self->polygon, first) = kSpawnMark;

                // On along the polygon, as far as the path's end.
                u32 edge = NextEdge(*self->polygon, first);
                UnkSegment2D side = self->polygon->Edge(edge);
                while (first != edge && (side.end.x < end.x || IsNear(side.end.x, end.x))) {
                    self->saved.EmplaceBack(UnkSavedEdge(edge, EdgeMark(self->polygon, edge)));
                    EdgeMark(self->polygon, edge) = kSpawnMark;
                    if (!HasNextEdge(*self->polygon, edge))
                        break;
                    edge = NextEdge(*self->polygon, edge);
                    UnkSegment2D next = self->polygon->Edge(edge);
                    fn_7100125b44(&side, &next);
                }
            }
        }
    }

    if (self->visible && self->models[0] && self->models[1] && self->models[2])
        self->ShowModels(true);
}
