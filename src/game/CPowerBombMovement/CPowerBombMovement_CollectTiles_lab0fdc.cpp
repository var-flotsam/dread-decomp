// CPowerBombMovement's unit (tools/tu_map.py unit 1612): queries the collision tree with a circle around the
// bomb's actor and keeps every breakable tile group it touches, once per id, in the movement's dictionary (a weak
// handle for each).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern void* g_unk_7101a95690[];

struct UnkPbMovement_lab0ab0;

static inline void ReleaseRef_lab0fdc(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// A breakable tile group as this unit reads it.
struct UnkPbTileGroup_lab0fdc : ReflectedObject {
    u8 pad_0x8[0x8];
    u32 id;  // 0x10
};

struct UnkPbHitShape_lab0fdc {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // 0x10
};

struct UnkPbHitEntry_lab0fdc : UnkRefObject {
    u8 pad_0xc[0x4];
    UnkPbHitShape_lab0fdc* shape;  // 0x10
};

#pragma pack(push, 4)
struct UnkPbHitRecord_lab0fdc {
    UnkPbHitEntry_lab0fdc* first;
    UnkRefObject* second;
    u8 pad_0x10[0x38];
};

// The hits of one query (vtable g_unk_7101a23c80).
struct UnkPbHitList_lab0fdc {
    void** vtable;
    u32 count;
    u8 storage[128 * sizeof(UnkPbHitRecord_lab0fdc)];  // 0xc
    u32 pad_0x240c;

    UnkPbHitRecord_lab0fdc* items() { return reinterpret_cast<UnkPbHitRecord_lab0fdc*>(storage); }

    UnkPbHitList_lab0fdc() {
        vtable = g_unk_7101a23c80 + 2;
        count = 0;
    }
    ~UnkPbHitList_lab0fdc() {
        vtable = g_unk_7101a23c80 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_lab0fdc(items()[i].second);
            ReleaseRef_lab0fdc(items()[i].first);
        }
        count = 0;
    }
};

// The query's visitor (vtable g_unk_7101a95690): the hits and the collision components among them.
struct UnkPbHitVisitor_lab0fdc : UnkPbHitList_lab0fdc {
    u32 componentCount;  // 0x2410
    u8 componentStorage[128 * sizeof(void*)];

    UnkPbHitVisitor_lab0fdc() {
        vtable = g_unk_7101a95690 + 2;
        componentCount = 0;
    }
    ~UnkPbHitVisitor_lab0fdc() { componentCount = 0; }
};
#pragma pack(pop)
static_assert(sizeof(UnkPbHitRecord_lab0fdc) == 0x48, "record");
static_assert(__builtin_offsetof(UnkPbHitVisitor_lab0fdc, componentCount) == 0x2410, "list");

// A counted reference to a weak handle; a copy is an assignment into an empty reference.
struct UnkPbTileRef_lab0fdc {
    WeakHandle* handle = nullptr;

    explicit UnkPbTileRef_lab0fdc(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    UnkPbTileRef_lab0fdc(const UnkPbTileRef_lab0fdc& other) { AssignRef(&handle, other.handle); }
    ~UnkPbTileRef_lab0fdc() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

using UnkPbTileMap_lab0fdc = base::global::CRntDictionary<u32, UnkPbTileRef_lab0fdc>;

struct UnkPowerBombMovement_lab0fdc {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x4f0 - 0x38];
    UnkPbTileMap_lab0fdc tiles;  // 0x4f0
};
static_assert(__builtin_offsetof(UnkPowerBombMovement_lab0fdc, tiles.first) == 0x530, "movement");

// The node of `id` in the dictionary, or null.
static inline UnkPbTileMap_lab0fdc::TNode* FindNode_lab0fdc(const UnkPbTileMap_lab0fdc& tiles, const u32& id) {
    if (tiles.buckets.count == 0)
        return nullptr;
    u32 index = base::global::CRntDictionaryHash<u32>::Of(id) % tiles.buckets.capacity;
    UnkPbTileMap_lab0fdc::TNode* const* bucket = tiles.buckets.data + index;
    if (!bucket)
        return nullptr;
    for (UnkPbTileMap_lab0fdc::TNode* node = *bucket; node; node = node->bucket_next)
        if (node->key == id)
            return node;
    return nullptr;
}

// The weak handle of `target`, created on first use (the count first, as a base's constructor sets it).
static inline WeakHandle* HandleOf_lab0fdc(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The circle the blast reaches; it takes its centre by value.
struct UnkPbBlastShape_lab0fdc : UnkLavaDropsShape_A2_b71 {
    UnkPbBlastShape_lab0fdc(base::math::Vector3 center, f32 radius) : UnkLavaDropsShape_A2_b71(&center, radius) {}
};

// The address of a temporary, for the callees that take their argument by pointer.
template <class T>
static inline T* AddressOf(T&& value) {
    return &value;
}

void fn_7100ab0fdc(UnkPbMovement_lab0ab0* movement, f32 radius) {
    auto* self = reinterpret_cast<UnkPowerBombMovement_lab0fdc*>(movement);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return;
    UnkPbHitVisitor_lab0fdc hits;
    if (QueryCollisionTreeForTransformedShapeOverlaps(
            tree, 0x80000,
            reinterpret_cast<UnkShape*>(AddressOf(UnkPbBlastShape_lab0fdc(Position(self->actor), radius))),
            reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &hits, 0)) {
        for (UnkPbHitRecord_lab0fdc *it = hits.items(), *end = it + hits.count; it != end; ++it) {
            ReflectedObject* object = it->first->shape->object;
            if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484()))
                continue;
            u32 id = static_cast<UnkPbTileGroup_lab0fdc*>(object)->id;
            if (FindNode_lab0fdc(self->tiles, id))
                continue;
            self->tiles.Insert(id, UnkPbTileRef_lab0fdc(HandleOf_lab0fdc(reinterpret_cast<UnkWeakTarget*>(object))));
        }
    }
}
