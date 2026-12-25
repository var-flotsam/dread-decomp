// UnkTU1442 (tools/tu_map.py unit 1442): gathers the smart-link steps that lie on the owner's path. It walks
// round the corner the path's current point sits on, then asks every smart-link rule of the owner's group for
// steps and keeps those whose cell and side the path passes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkPath442.h"
#include "game/UnkTU1442.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU367.h"
#include "game/UnkTU376.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

#include <new>

using namespace base::global;
using base::math::CVector2D;

// A file-path id (on CFilePathStrId's pool) that moves, and whose release reloads the id and its
// count after the decrement.
struct UnkLinkPath_ovb0128 : FilePathStrIdBase {
    UnkLinkPath_ovb0128() {
        data = nullptr;
        if (!g_file_path_pool)
            EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    UnkLinkPath_ovb0128(const UnkLinkPath_ovb0128& other) : FilePathStrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    UnkLinkPath_ovb0128(UnkLinkPath_ovb0128&& other) : FilePathStrIdBase(other) {
        other.data = &g_file_path_pool->empty;
    }
    ~UnkLinkPath_ovb0128() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A counted reference to a resource (base/core/CAsset.h); moves copy it.
struct UnkSmartLinkRef_ovb0128 {
    base::core::CAsset* ptr;

    UnkSmartLinkRef_ovb0128() : ptr(nullptr) {}
    UnkSmartLinkRef_ovb0128(const UnkSmartLinkRef_ovb0128& other) : ptr(nullptr) {
        if (base::core::CAsset* p = other.ptr)
            Assign(p);
    }
    ~UnkSmartLinkRef_ovb0128() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }

    // Takes a reference to p (not null), dropping the held one.
    void Assign(base::core::CAsset* p) {
        ++p->ref_count;
        if (base::core::CAsset* old = ptr) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        ptr = p;
    }
};

struct UnkSmartLinkEntry_ovb0128 {
    UnkLinkPath_ovb0128 path;
    UnkSmartLinkRef_ovb0128 object;
};

// Copy-constructs the array of a group's links.
void fn_71002681a8(base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* self,
                   const base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* other);
// The links of a smart-link group.
const base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* fn_710026626c(void* group);
// The widths the owner's body needs to pass an opening.
UnkVec2Result fn_71010fb200(UnkComponent_7100286798* self);
// Whether the path loops round.
bool fn_710035e53c(const UnkPath442* self);

// A step of a smart link: the 0x100-byte object of game/UnkObject_0x100.h, read for the cell and side it
// starts from.
struct UnkLinkStep_l96cdec {
    u8 pad_0x0[0x1c];
    u8 side;  // 0x1c
    u8 pad_0x1d;
    u16 cell;  // 0x1e
    u8 pad_0x20[0x100 - 0x20];

    UnkLinkStep_l96cdec() { fn_71002b57bc(Object()); }
    UnkLinkStep_l96cdec(const UnkLinkStep_l96cdec& other) { fn_71002b58c0(Object(), other.Object()); }
    ~UnkLinkStep_l96cdec() { fn_71002b6094(Object()); }
    UnkLinkStep_l96cdec& operator=(const UnkLinkStep_l96cdec& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkLinkStep_l96cdec) == 0x100, "layout");

// Up to ten steps in place (the storage is constructed one step at a time).
struct UnkLinkSteps_l96cdec {
    u32 count;
    u8 storage[10 * sizeof(UnkLinkStep_l96cdec)];

    UnkLinkSteps_l96cdec() : count(0) {}
    ~UnkLinkSteps_l96cdec() { Clear(); }
    UnkLinkStep_l96cdec* At(u32 i) { return reinterpret_cast<UnkLinkStep_l96cdec*>(storage) + i; }
    UnkLinkStep_l96cdec* begin() { return At(0); }
    UnkLinkStep_l96cdec* end() { return At(count); }
    void Clear() {
        for (u32 i = 0; i < count; ++i)
            At(i)->~UnkLinkStep_l96cdec();
        count = 0;
    }
    void PushBack(const UnkLinkStep_l96cdec& step) {
        new (At(count)) UnkLinkStep_l96cdec(step);
        ++count;
    }
};
static_assert(sizeof(UnkLinkSteps_l96cdec) == 0xa04, "layout");

// A point of the path: the cell and the side of it the path crosses.
struct UnkPathPoint_l96cdec {
    u16 cell;
    u8 side;
};

// The owner's AI component.
struct UnkLinkAI_l96cdec : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1e0 - 0x8];
    void* group;  // 0x1e0: the smart-link group
    u8 pad_0x1e8[0x208 - 0x1e8];
    u32 layer_mask;  // 0x208
    u8 pad_0x20c[0x218 - 0x20c];
    u32 field_0x218;
    u8 pad_0x21c[0x228 - 0x21c];
    u32 field_0x228;
};

struct UnkLinkMover_l96cdec {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x68 - 0x18];
    UnkPath442 path;  // 0x68

    // The component when it is a char-class AI, or null.
    UnkLinkAI_l96cdec* AI() const {
        base::reflection::ReflectedObject* object = component;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()))
            return static_cast<UnkLinkAI_l96cdec*>(object);
        return nullptr;
    }
};

struct UnkLinkOwner_l96cdec {
    u8 pad_0x0[0x240];
    UnkLinkMover_l96cdec* mover;  // 0x240
};

// A smart link of a rules object; vf_0x40 lists the steps it offers from a cell's side.
struct UnkSmartLink_l96cdec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40(UnkLinkOwner_l96cdec* owner, UnkNavMesh* mesh, u32 flags, u16 cell, u8 side,
                         const CVector2D* direction, const void* params, void* context,
                         UnkLinkSteps_l96cdec* out, u32 a, u32 b);
};

// navmesh::CDynamicSmartLinkRules: a counted resource with its links at +0x68.
struct UnkLinkRules_l96cdec : base::reflection::ReflectedObject {
    u8 pad_0x8[0x68 - 0x8];
    UnkSmartLink_l96cdec** links;  // 0x68
    u32 count;                     // 0x70

    UnkSmartLink_l96cdec** begin() const { return links; }
    UnkSmartLink_l96cdec** end() const { return links + count; }
};

struct UnkLinkWalker_l96cdec {
    u8 pad_0x0[0x30];
    UnkLinkOwner_l96cdec* owner;  // 0x30
    u8 pad_0x38[0x9c - 0x38];
    u32 index;  // 0x9c: the current point of the path
    u8 pad_0xa0[0xf4 - 0xa0];
    CVector2D direction;      // 0xf4
    u8 params[0x140 - 0xfc];  // 0xfc
    UnkLinkSteps_l96cdec steps;  // 0x140
    u8 pad_0xb44[4];
    UnkLinkStep_l96cdec step;  // 0xb48
};
static_assert(__builtin_offsetof(UnkLinkWalker_l96cdec, step) == 0xb48, "layout");

// A copy of a group's links, laid out as base::global::CRntVector (fn_71002681a8 builds it).
struct UnkLinkList_l96cdec {
    UnkSmartLinkEntry_ovb0128* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkLinkList_l96cdec(const base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* other) {
        fn_71002681a8(reinterpret_cast<base::global::CRntVector<UnkSmartLinkEntry_ovb0128>*>(this), other);
    }
    ~UnkLinkList_l96cdec() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                data[i].~UnkSmartLinkEntry_ovb0128();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
    UnkSmartLinkEntry_ovb0128* begin() { return data; }
    UnkSmartLinkEntry_ovb0128* end() { return data + count; }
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

static inline u32 QueryFlags(UnkLinkAI_l96cdec* ai) {
    return fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai));
}

static inline bool IsNear(f32 center, f32 value) {
    return value - 0.001f <= center && value + 0.001f >= center;
}

static inline const UnkPathPoint_l96cdec* PointAt(const UnkPath442* path, u32 i) {
    return reinterpret_cast<const UnkPathPoint_l96cdec*>(GetPathSegmentEntryOrFallback(path, i));
}

static inline bool Passes(const UnkPath442* path, u32 i, const UnkLinkStep_l96cdec& step) {
    const UnkPathPoint_l96cdec* point = PointAt(path, i);
    return point->cell == step.cell && point->side == step.side;
}

// The cross product of two 2D vectors, b by a.
static inline f32 Cross(f32 ax, f32 ay, f32 bx, f32 by) {
    return ay * bx - ax * by;
}

static inline CVector2D Negated(const CVector2D& v) {
    return {-v.x, -v.y};
}

// Whether the values name a side of a cell.
static inline bool IsSide(u16 cell, u8 side) {
    return side != 0xff && cell != 0xffff;
}

void fn_710096cdec(char* raw, bool backwards) {
    UnkLinkWalker_l96cdec* self = reinterpret_cast<UnkLinkWalker_l96cdec*>(raw);

    self->steps.Clear();
    self->step = UnkLinkStep_l96cdec();

    UnkLinkMover_l96cdec* mover = self->owner->mover;
    UnkLinkAI_l96cdec* ai = mover ? mover->AI() : nullptr;
    if (!ai)
        return;
    void* group = ai->group;
    if (!group)
        return;
    const UnkPath442* path = &self->owner->mover->path;
    if (path->SegmentCount() == 0)
        return;

    u32 start = self->index;
    const UnkPathPoint_l96cdec* point = PointAt(path, start);
    CVector2D direction;
    if (backwards) {
        direction = Negated(self->direction);
    } else {
        direction.x = self->direction.x;
        direction.y = self->direction.y;
    }
    UnkLinkMover_l96cdec* layered = self->owner->mover;
    UnkLinkAI_l96cdec* layers = layered ? layered->AI() : nullptr;
    u32 mask = layers ? layers->layer_mask : 0;

    u16 cell = point->cell;
    u8 side = point->side;
    bool forward = true;
    if (IsSide(point->cell, side)) {
        if (UnkNavMesh* mesh = NavMeshManager()->navmesh) {
            u16 next_cell = 0xffff;
            u8 next_side = 0xff;
            UnkNavMeshSideSegment segment;
            segment.start.x = 0.0f;
            segment.start.y = 0.0f;
            segment.end.x = 0.0f;
            segment.end.y = 0.0f;
            segment.field_0x10 = -1.0f;
            fn_71002afea8(fn_710027a33c(mesh, cell), &side, &segment);
            UnkVec2Result normal = fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&segment));
            forward = Cross(normal.x, normal.y, direction.x, direction.y) > 0.0f;
            UnkVec2Result widths = fn_71010fb200(reinterpret_cast<UnkComponent_7100286798*>(mover));
            bool stopped = false;
            while (!stopped && fn_710027c460(mesh, cell, side, forward, reinterpret_cast<const CVector2D*>(&widths),
                                             QueryFlags(ai), &next_cell, &next_side)) {
                UnkNavMeshCell* next = fn_710027a33c(mesh, next_cell);
                const UnkNavMeshEdge* edge = fn_71002afbe4(next, &next_side);
                if (IsNear(-edge->field_0x10, normal.x) && IsNear(edge->field_0xc, normal.y) &&
                    (mask == 0 || ((fn_71002b009c(fn_710027a33c(mesh, cell)) ^ fn_71002b009c(next)) & mask) == 0)) {
                    side = next_side;
                    cell = next_cell;
                } else {
                    stopped = true;
                }
            }
        }
    }

    UnkLinkList_l96cdec links(fn_710026626c(group));
    for (UnkSmartLinkEntry_ovb0128 link : links) {
        base::core::CAsset* object = link.object.ptr;
        if (!object)
            continue;
        UnkLinkRules_l96cdec* rules = reinterpret_cast<UnkLinkRules_l96cdec*>(object);
        if (!fn_710009d50c(rules->refl_GetDynamicClass(), fn_710026cad8()))
            continue;
        for (UnkSmartLink_l96cdec* smart : *rules) {
            UnkLinkSteps_l96cdec offered;
            UnkNavMesh* mesh = NavMeshManager()->navmesh;
            smart->vf_0x40(self->owner, mesh, QueryFlags(ai), cell, side, &direction, self->params,
                           fn_71010fb398(reinterpret_cast<UnkComponent_7100286798*>(mover)), &offered,
                           ai->field_0x228, ai->field_0x218);
            for (UnkLinkStep_l96cdec* step = offered.begin(); step != offered.end(); ++step) {
                // Search the path from the current point in the walk's direction and, when the path is a loop,
                // round again from the other end.
                s32 delta = forward ? 1 : -1;
                bool found = false;
                u32 i = start;
                if (!fn_710035e53c(path)) {
                    for (; i < path->SegmentCount(); i += delta) {
                        if (Passes(path, i, *step)) {
                            found = true;
                            break;
                        }
                    }
                } else {
                    for (; i < path->SegmentCount(); i += delta) {
                        if (Passes(path, i, *step)) {
                            found = true;
                            break;
                        }
                    }
                    i = forward ? 0 : path->SegmentCount() - 1;
                    while (!found && i != start) {
                        if (Passes(path, i, *step))
                            found = true;
                        else
                            i += delta;
                    }
                }
                if (found)
                    self->steps.PushBack(*step);
            }
        }
    }
}
