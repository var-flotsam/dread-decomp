// Unit 365 (navmesh::CNavMeshGenerator): a generator pass that builds a collision object for the
// "MergeHorizontalVertical" step, registers it with the collision manager's tracker under "Changes"
// and "Layer", runs the later pass over it and releases it. Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::global::CStrId;
extern char g_unk_7101a20ff0[];

struct UnkNavGenerator_ovb0229;
struct UnkTree_c96c;
struct UnkTileOutlineList;

void fn_71002916e8(UnkNavGenerator_ovb0229* self, u8* region, u8* part, const CStrId& name, f32 value);
void fn_710028e928(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b);
void fn_7100d5c96c(UnkTree_c96c* self, const CStrId* id, u32 mask);

struct UnkNode30_l291390 {
    u8 pad_0x0[0x30];
    UnkNode30_l291390* next;  // 0x30
};

struct UnkListA_l291390 : base::UnkVtableList<UnkNode30_l291390> {
    UnkListA_l291390() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20ff0 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    // The slot after the last node (a walk the original keeps).
    UnkNode30_l291390** End() {
        UnkNode30_l291390** slot = &head;
        while (*slot)
            slot = &(*slot)->next;
        return slot;
    }
    ~UnkListA_l291390() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20ff0 + 0x10);
        Clear();
    }
};

struct UnkListB_l291390 : base::UnkVtableList<UnkNode30_l291390> {
    UnkListB_l291390() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkListB_l291390() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        Clear();
    }
};

struct UnkPart_l291390 {
    u8 data[0x40];
    UnkPart_l291390() { fn_7100123eb4(reinterpret_cast<UnkTileOutlineList*>(this)); }
    ~UnkPart_l291390() { fn_7100123fb0(reinterpret_cast<UnkTileOutlineList*>(this)); }
};


void fn_710028b724(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l291390* list, void* extra,
                   f32 value);
void fn_710028f954(UnkNoArg, UnkCollisionObject* entry, UnkListA_l291390* list, UnkPart_l291390* part, void* extra);
void fn_7100290b20(UnkPart_l291390* part, UnkListA_l291390* a, UnkListB_l291390* b, UnkListB_l291390* c, bool flag);

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

u32 fn_7100291390(UnkNavGenerator_ovb0229* self, u8* region, u8* out) {
    UnkCollisionObject* entry;
    fn_71002916e8(self, region, reinterpret_cast<u8*>(&entry), CStrId("MergeHorizontalVertical", true), -1.0f);
    UnkListA_l291390 list;
    fn_710028b724(self, entry, &list, nullptr, 30000.0f);
    UnkTracker_71008618cc* tracker;
    {
        CStrId changes("Changes", true);
        tracker = static_cast<UnkTracker_71008618cc*>(
            fn_7100d475ec(reinterpret_cast<UnkStruct_71007e44b8*>(Manager()), &changes, 0x200));
    }
    {
        CStrId layer("Layer", true);
        fn_7100d5c96c(reinterpret_cast<UnkTree_c96c*>(tracker), &layer, 1);
    }
    fn_7100d59994(tracker, reinterpret_cast<base::reflection::ReflectedObject*>(entry));
    list.End();
    UnkPart_l291390 part;
    fn_710028f954(UnkNoArg(), entry, &list, &part, nullptr);
    fn_7100d46c60(Manager(), entry);
    entry = nullptr;
    UnkListB_l291390 list_b;
    UnkListB_l291390 list_c;
    fn_7100290b20(&part, &list, &list_b, &list_c, true);
    fn_710028e928(self, reinterpret_cast<u8*>(&part), reinterpret_cast<u8*>(&list_b), out);
    return 0;
}
