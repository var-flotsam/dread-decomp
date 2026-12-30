// navmesh::CNavMeshGenerator's unit: empties the list `out`, then walks every sub-area's objects and adds
// to it, once each, the key of the component each linked entry's object carries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CScenario.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU365.h"

struct UnkRefl_fn_71002a597c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71002a597c>(void*);

struct UnkRefl_fn_71002a5a58;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71002a5a58>(void*);

struct UnkScenarioKey_ovb0032;
struct UnkScenarioLayer_ovb0032;

struct UnkKeyNode_l292e20 {
    void* key;
    UnkKeyNode_l292e20* next;
};

struct UnkKeyList_l292e20 {
    u8 pad_0x0[0x8];
    u32 count;
    UnkKeyNode_l292e20* head;
    UnkKeyNode_l292e20* tail;
    base::IAllocator* allocator;
    u32 flags;
};

struct UnkAreaObject_l292e20 {
    u8 pad_0x0[0x50];
    base::global::CStrId id;
};

struct UnkArea_l292e20 {
    u8 pad_0x0[0x10];
    UnkAreaObject_l292e20** objects;
    u32 object_count;
    u8 pad_0x1c[0x188 - 0x1c];
};

struct UnkEntry_l292e20 {
    u8 pad_0x0[0x40];
};

struct UnkEntryList_l292e20 {
    UnkEntry_l292e20* data;
    u32 count;
};

struct UnkKeyHolder_l292e20 {
    u8 pad_0x0[0x30];
    void* key;
};

struct UnkFirstComponent_l292e20 {
    u8 pad_0x0[0x130];
    UnkKeyHolder_l292e20* holder;
};

struct UnkSecondComponent_l292e20 {
    u8 pad_0x0[0xa0];
    void* key;
};

static inline UnkSubAreaMgr_b190* SubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaMgr_b190*>(manager);
}

static inline UnkEntryList_l292e20* AreaEntries(UnkGameManagerSub_0x608* points, u32 kind,
                                                const base::global::CStrId* id) {
    return static_cast<UnkEntryList_l292e20*>(
        fn_71011a3234(reinterpret_cast<UnkScenarioLayer_ovb0032*>(points), kind,
                      reinterpret_cast<UnkScenarioKey_ovb0032* const*>(id)));
}

static inline UnkBreakableTarget* EntryTarget(UnkEntry_l292e20* entry) {
    return *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(entry));
}

static inline bool HasObject(UnkEntry_l292e20* entry) {
    UnkBreakableTarget* target = EntryTarget(entry);
    return target && target->field_0x10;
}

static inline void* EntryObject(UnkEntry_l292e20* entry) {
    UnkBreakableTarget* target = EntryTarget(entry);
    return target ? target->field_0x10 : nullptr;
}

// Appends `key` unless the list already holds it.
static inline void AddUnique(UnkKeyList_l292e20* list, void* key) {
    for (UnkKeyNode_l292e20* node = list->head; node; node = node->next) {
        if (node->key == key)
            return;
    }
    UnkKeyNode_l292e20* node = static_cast<UnkKeyNode_l292e20*>(
        list->allocator->Allocate(sizeof(UnkKeyNode_l292e20), 8, list->flags));
    if (!node)
        return;
    node->key = key;
    node->next = nullptr;
    if (list->count == 0) {
        list->head = node;
        list->tail = node;
        list->count = 1;
    } else {
        list->tail->next = node;
        node->next = nullptr;
        list->tail = node;
        list->count++;
    }
}

void fn_7100292e20(UnkNoArg, UnkKeyList_l292e20* out) {
    for (UnkKeyNode_l292e20* node = out->head; node;) {
        UnkKeyNode_l292e20* next = node->next;
        out->allocator->Free(node);
        node = next;
    }
    out->count = 0;
    out->head = nullptr;
    out->tail = nullptr;

    UnkSubAreaMgr_b190* manager = SubAreaManager();
    if (manager->field_0x860.count == 0)
        return;

    UnkGameManagerSub_0x608* points = g_unk_7101d47310->field_0x608;
    UnkArea_l292e20* end = reinterpret_cast<UnkArea_l292e20*>(manager->field_0x860.data) + manager->field_0x860.count;
    for (UnkArea_l292e20* area = reinterpret_cast<UnkArea_l292e20*>(manager->field_0x860.data); area != end; ++area) {
        UnkAreaObject_l292e20** objects_end = area->objects + area->object_count;
        for (UnkAreaObject_l292e20** it = area->objects; it != objects_end; ++it) {
            if (!*it)
                continue;
            UnkEntryList_l292e20* list = AreaEntries(points, 0, &(*it)->id);
            if (!list)
                continue;
            UnkEntry_l292e20* entries_end = list->data + list->count;
            for (UnkEntry_l292e20* entry = list->data; entry != entries_end; ++entry) {
                if (HasObject(entry)) {
                    auto* first = reinterpret_cast<UnkFirstComponent_l292e20*>(
                        base::reflection::refl_FindTyped<UnkRefl_fn_71002a597c>(EntryObject(entry)));
                    if (first) {
                        UnkKeyHolder_l292e20* holder = first->holder;
                        if (holder && holder->key)
                            AddUnique(out, holder->key);
                        continue;
                    }
                }
                if (HasObject(entry)) {
                    auto* second = reinterpret_cast<UnkSecondComponent_l292e20*>(
                        base::reflection::refl_FindTyped<UnkRefl_fn_71002a5a58>(EntryObject(entry)));
                    if (second)
                        AddUnique(out, second->key);
                }
            }
        }
    }
}
