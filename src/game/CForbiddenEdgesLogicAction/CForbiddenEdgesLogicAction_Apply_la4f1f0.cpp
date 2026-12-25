// CForbiddenEdgesLogicAction's unit: looks up the edges of the action's shape in the navmesh and hands them to the
// target's group as the action's mode says (fn_71002885e8 for 0, fn_7100288904 for 1).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkArray_0x4.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

void fn_7100288904(void* self, const UnkArray_0x4* entries);
void fn_71002885e8(void* self, const UnkArray_0x4* entries);

struct UnkNavEntry_la4f1f0 {
    u8 pad_0x0[0x28];
};

// The entries by key: two arrays side by side.
struct UnkNavEntryMap_la4f1f0 {
    UnkNavEntry_la4f1f0* entries;  // 0x0
    void** keys;                   // 0x8
    u32 count;                     // 0x10

    UnkNavEntry_la4f1f0* End() { return &entries[count]; }

    UnkNavEntry_la4f1f0* Find(void* const& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &entries[i];
        }
        return End();
    }

    // The entry of the key, or null.
    UnkNavEntry_la4f1f0* Get(void* const& key) {
        UnkNavEntry_la4f1f0* entry = Find(key);
        return entry != End() ? entry : nullptr;
    }
};

struct UnkNavMeshTable_la4f1f0 {
    u8 pad_0x0[0x310];
    UnkNavEntryMap_la4f1f0 edges;  // 0x310
};

struct UnkEdgeKeyed_la4f1f0 {
    u8 pad_0x0[0x30];
    void* key;  // 0x30
};

struct UnkEdgeTarget_la4f1f0 {
    u8 pad_0x0[0x30];
    u8 name[8];  // 0x30
};

struct UnkEdgeTargetHandle_la4f1f0 : base::RefCounted {
    UnkEdgeTarget_la4f1f0* field_0x10;
};

struct UnkEdgeSinkHandle_la4f1f0 : base::RefCounted {
    UnkEdgeKeyed_la4f1f0* field_0x10;
};

struct UnkForbiddenEdges_la4f1f0 {
    u8 pad_0x0[0x18];
    u8 field_0x18[0x28];
    u32 targetState;  // 0x40
    u8 pad_0x44[4];
    base::CountedRef target;  // 0x48
    u8 pad_0x50[8];
    u8 field_0x58[0x28];
    u32 sinkState;  // 0x80
    u8 pad_0x84[4];
    base::CountedRef sink;  // 0x88
    s32 mode;               // 0x90
};
static_assert(__builtin_offsetof(UnkForbiddenEdges_la4f1f0, target) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkForbiddenEdges_la4f1f0, sink) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkForbiddenEdges_la4f1f0, mode) == 0x90, "layout");

// The action's target, resolving the handle first if it is still pending.
static inline UnkEdgeTarget_la4f1f0* Target_la4f1f0(UnkForbiddenEdges_la4f1f0* self) {
    if (self->targetState == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->field_0x18);
            fn_710031d208(&self->target, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->targetState = 2;
    }
    auto* handle = static_cast<UnkEdgeTargetHandle_la4f1f0*>(self->target.ptr);
    return handle ? handle->field_0x10 : nullptr;
}

// The same for the object whose key finds the edges.
static inline UnkEdgeKeyed_la4f1f0* Keyed_la4f1f0(UnkForbiddenEdges_la4f1f0* self) {
    if (self->sinkState == 1) {
        {
            UnkRefPtr fresh = fn_710023b580(self->field_0x58);
            fn_7100234f78(&self->sink, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->sinkState = 2;
    }
    auto* handle = static_cast<UnkEdgeSinkHandle_la4f1f0*>(self->sink.ptr);
    return handle ? handle->field_0x10 : nullptr;
}

static inline UnkNavMeshManager* NavManager_la4f1f0() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

void fn_7100a4f1f0(UnkForbiddenEdges_la4f1f0* self) {
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    auto* mesh = reinterpret_cast<UnkNavMeshTable_la4f1f0*>(NavManager_la4f1f0()->navmesh);
    if (!mesh || !Keyed_la4f1f0(self) || !Target_la4f1f0(self))
        return;
    UnkNavMeshManager* manager = NavManager_la4f1f0();
    void* group = fn_7100ec1344(manager, reinterpret_cast<const base::global::CStrId*>(Target_la4f1f0(self)->name));
    if (!group)
        return;
    UnkNavEntry_la4f1f0* entry = mesh->edges.Get(Keyed_la4f1f0(self)->key);
    if (!entry)
        return;
    switch (self->mode) {
    case 0:
        fn_71002885e8(group, reinterpret_cast<const UnkArray_0x4*>(entry));
        break;
    case 1:
        fn_7100288904(group, reinterpret_cast<const UnkArray_0x4*>(entry));
        break;
    }
}
