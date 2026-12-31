// Unit 1115 (the registry of objects): finds the registered object nearest a point that has a neighbour it
// accepts and that the navigation mesh can reach from the point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

struct UnkEntity_l6faf58;
struct UnkModel;
struct UnkWorldGraphHolder;

bool fn_71006faf58(UnkEntity_l6faf58* self, bool force, u32 mode, u32 key);
void* CWorldGraph_GetNodeAt(UnkWorldGraphHolder* self, u32 index);
bool fn_7100ec1454(UnkNavMeshManager* manager, UnkModel* a, UnkModel* b, u32 flags, bool flag_b);

// A cell of the mesh as this function reads it: the model it belongs to.
struct UnkCellModel_l6fa9a0 {
    u8 pad_0x0[0x68];
    UnkModel* model;  // 0x68
};

// A node of the world graph, and the actor it stands for.
struct UnkGraphNode_l6fa9a0 {
    u8 pad_0x0[0x18];
    UnkCellModel_l6fa9a0* actor;  // 0x18
};

struct UnkRegistryOwner_l6fa9a0 {
    u8 pad_0x0[0xc8];
    UnkWorldGraphHolder* graph;  // 0xc8
};

struct UnkKeys_l6fa9a0 : base::global::CRntVector<u32> {
    UnkKeys_l6fa9a0() : base::global::CRntVector<u32>(0xf) {}
    ~UnkKeys_l6fa9a0() { Free(); }
};

struct UnkRegistered_l6fa9a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkVec2Result GetPosition();  // 0x10

    UnkGraphNode_l6fa9a0* GetNode() {
        return static_cast<UnkGraphNode_l6fa9a0*>(CWorldGraph_GetNodeAt(owner->graph, index));
    }

    // The vector's append, with its growth to the next multiple of the step (and its hang without one).
    static void Append(base::global::CRntVector<u32>& keys, u32 key) {
        u32 count = keys.count;
        const u32 old_capacity = keys.capacity;
        u32 capacity = old_capacity;
        if (old_capacity <= count && keys.step != 0)
            capacity = keys.GrownCapacity(count);
        if (static_cast<s32>(count) >= static_cast<s32>(capacity))
            for (;;) {
            }
        if (old_capacity < capacity) {
            u32* old = keys.data;
            u32* grown = static_cast<u32*>(
                keys.allocator->Allocate(static_cast<u64>(capacity) * sizeof(u32), 8, keys.flags));
            if (old) {
                __builtin_memcpy(grown, old, static_cast<u64>(count) * sizeof(u32));
                keys.allocator->Free(old);
            }
            keys.data = grown;
            keys.capacity = capacity;
        }
        keys.data[count] = key;
        ++keys.count;
    }

    UnkKeys_l6fa9a0 Accepted(bool force, u32 mode) {
        UnkKeys_l6fa9a0 accepted;
        for (u32 key : neighbours) {
            if (fn_71006faf58(reinterpret_cast<UnkEntity_l6faf58*>(this), force, mode, key))
                Append(accepted, key);
        }
        return accepted;
    }

    // The squared distance to `point`.
    f32 DistanceSq(const base::math::CVector2D& point) {
        UnkVec2Result pos = GetPosition();
        f32 dx = pos.x - point.x;
        f32 dy = pos.y - point.y;
        return dx * dx + dy * dy;
    }

    u32 index;  // 0x8
    u8 pad_0xc[0xc];
    base::global::CRntVector<u32> neighbours;  // 0x18
    u8 pad_0x40[0x28];
    UnkRegistryOwner_l6fa9a0* owner;  // 0x68
};
static_assert(__builtin_offsetof(UnkRegistered_l6fa9a0, owner) == 0x68, "UnkRegistered_l6fa9a0 layout");

struct UnkRegistry_l6fa9a0 {
    u8 pad_0x0[0x68];
    base::global::CRntVector<UnkRegistered_l6fa9a0*> objects;  // 0x68
};

static inline UnkNavMeshManager* GetNavMeshManager() {
    if (!g_unk_71726a4510) {
        auto* manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

UnkRegistered_l6fa9a0* fn_71006fa9a0(UnkRegistry_l6fa9a0* self, const base::math::CVector2D* point, bool force,
                                     u32 mode) {
    UnkNavMesh* mesh = GetNavMeshManager()->navmesh;
    if (!mesh)
        return nullptr;
    u16 cell = CNavMesh_FindCellIndexAtPoint(mesh, point, 1);
    if (cell == 0xffff)
        return nullptr;
    UnkModel* from = reinterpret_cast<UnkCellModel_l6fa9a0*>(&fn_710027a328(mesh, cell))->model;
    if (!from)
        return nullptr;

    UnkRegistered_l6fa9a0* nearest = nullptr;
    f32 nearest_distance = 3.4028235e38f;
    for (UnkRegistered_l6fa9a0* object : self->objects) {
        UnkKeys_l6fa9a0 accepted = object->Accepted(force, mode);
        if (accepted.count != 0) {
            f32 distance = object->DistanceSq(*point);
            if (distance < nearest_distance) {
                UnkCellModel_l6fa9a0* actor = object->GetNode()->actor;
                if (actor) {
                    UnkModel* to = actor->model;
                    if (fn_7100ec1454(GetNavMeshManager(), from, to, 1, false)) {
                        nearest = object;
                        nearest_distance = distance;
                    }
                }
            }
        }
    }
    return nearest;
}
