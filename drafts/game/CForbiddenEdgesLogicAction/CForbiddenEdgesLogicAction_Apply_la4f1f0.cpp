// CForbiddenEdgesLogicAction unit: looks up the navmesh entry of the action's target in the mesh's table and
// applies the action's mode to it (fn_7100288904 for 1, fn_71002885e8 for 0). Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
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

struct UnkNavMeshTable_la4f1f0 {
    u8 pad_0x0[0x310];
    UnkNavEntry_la4f1f0* entries;  // 0x310
    void** keys;                   // 0x318
    u32 count;                     // 0x320
};

struct UnkEdgeSink_la4f1f0 : base::RefCounted {
    void* field_0x10;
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
    s32 sinkState;  // 0x80
    u8 pad_0x84[4];
    base::CountedRef sink;  // 0x88
    u32 mode;               // 0x90
};
static_assert(__builtin_offsetof(UnkForbiddenEdges_la4f1f0, target) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkForbiddenEdges_la4f1f0, sink) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkForbiddenEdges_la4f1f0, mode) == 0x90, "layout");

static inline void TakeTarget_la4f1f0(UnkForbiddenEdges_la4f1f0* self) {
    if (self->targetState == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x18);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->targetState = 2;
    }
}

static inline void TakeSink_la4f1f0(UnkForbiddenEdges_la4f1f0* self) {
    if (self->sinkState == 1) {
        {
            UnkRefPtr ref = fn_710023b580(self->field_0x58);
            fn_7100234f78(&self->sink, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        self->sinkState = 2;
    }
}

static inline UnkNavMeshManager* NavManager_la4f1f0() {
    UnkNavMeshManager* m = g_unk_71726a4510;
    if (!m) {
        m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return m;
}

void fn_7100a4f1f0(UnkForbiddenEdges_la4f1f0* self) {
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    auto* mesh = reinterpret_cast<UnkNavMeshTable_la4f1f0*>(NavManager_la4f1f0()->navmesh);
    if (!mesh)
        return;
    TakeSink_la4f1f0(self);
    auto* sinkHandle = static_cast<UnkEdgeSinkHandle_la4f1f0*>(self->sink.ptr);
    if (!sinkHandle || !sinkHandle->field_0x10)
        return;
    TakeTarget_la4f1f0(self);
    auto* targetHandle = static_cast<UnkEdgeTargetHandle_la4f1f0*>(self->target.ptr);
    if (!targetHandle || !targetHandle->field_0x10)
        return;
    UnkNavMeshManager* manager = NavManager_la4f1f0();
    TakeTarget_la4f1f0(self);
    targetHandle = static_cast<UnkEdgeTargetHandle_la4f1f0*>(self->target.ptr);
    UnkEdgeTarget_la4f1f0* t = targetHandle ? targetHandle->field_0x10 : nullptr;
    void* group = fn_7100ec1344(manager, reinterpret_cast<const base::global::CStrId*>(t->name));
    if (!group)
        return;
    TakeSink_la4f1f0(self);
    sinkHandle = static_cast<UnkEdgeSinkHandle_la4f1f0*>(self->sink.ptr);
    UnkEdgeKeyed_la4f1f0* keyed = sinkHandle ? sinkHandle->field_0x10 : nullptr;
    u32 count = mesh->count;
    UnkNavEntry_la4f1f0* base = mesh->entries;
    UnkNavEntry_la4f1f0* entry = base;
    if (count) {
        void** k = mesh->keys;
        void* key = keyed->key;
        for (UnkNavEntry_la4f1f0* it = base; it != base + count; ++it, ++k) {
            if (*k == key) {
                entry = it;
                break;
            }
        }
    }
    if (entry == &mesh->entries[count] || !entry)
        return;
    if (self->mode == 1)
        fn_7100288904(group, reinterpret_cast<const UnkArray_0x4*>(entry));
    else if (self->mode == 0)
        fn_71002885e8(group, reinterpret_cast<const UnkArray_0x4*>(entry));
}
