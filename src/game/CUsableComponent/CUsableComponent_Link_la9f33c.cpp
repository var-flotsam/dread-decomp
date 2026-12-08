// CUsableComponent's unit: when enabled, finds the one sub-area whose entries refer to the owner's
// object and keeps a weak reference (+0x510) to the object its linked entries name.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU365.h"
#include "game_s2/WeakHandle.h"

struct UnkUsableEntry_la9f33c {
    u8 pad_0x0[0x40];
};

struct UnkUsableEntryList_la9f33c {
    UnkUsableEntry_la9f33c* data;
    u32 count;
};

struct UnkUsableKeyed_la9f33c {
    u8 pad_0x0[0x30];
    void* key;
};

struct UnkSubAreaManager_la9f33c {
    u8 pad_0x0[0x860];
    u8 areas[8];
    u32 area_count;
};

struct UnkUsableComponent_la9f33c {
    u8 pad_0x0[0x30];
    UnkUsableKeyed_la9f33c* owner;
    u8 pad_0x38[0xf9 - 0x38];
    bool enabled;
    u8 pad_0xfa[0x510 - 0xfa];
    WeakHandle* linked;
};

struct UnkGeneratorRecord_ovb0120;
struct UnkLight_la7d13c;
struct UnkScenarioKey_ovb0032;
struct UnkScenarioLayer_ovb0032;
UnkGeneratorRecord_ovb0120* fn_7100a7cd10(base::global::CRntVector<UnkGeneratorRecord_ovb0120>* self, u32 index);
void* fn_71011a3234(UnkScenarioLayer_ovb0032* layers, u32 index, UnkScenarioKey_ovb0032* const* key);
UnkLight_la7d13c* fn_7100a7cfc4(void* object);

// The entries of one kind that the sub-area named `id` holds.
static inline UnkUsableEntryList_la9f33c* AreaEntries(UnkGameManagerSub_0x608* points, u32 kind,
                                                      const base::global::CStrId* id) {
    return static_cast<UnkUsableEntryList_la9f33c*>(
        fn_71011a3234(reinterpret_cast<UnkScenarioLayer_ovb0032*>(points), kind,
                      reinterpret_cast<UnkScenarioKey_ovb0032* const*>(id)));
}

static inline UnkSubArea* AreaAt(UnkSubAreaManager_la9f33c* manager, u32 index) {
    return reinterpret_cast<UnkSubArea*>(fn_7100a7cd10(
        reinterpret_cast<base::global::CRntVector<UnkGeneratorRecord_ovb0120>*>(manager->areas), index));
}

static inline UnkWeakTarget* TargetObject(void* object) {
    return reinterpret_cast<UnkWeakTarget*>(fn_7100a7cfc4(object));
}

static inline UnkSubAreaManager_la9f33c* SubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_la9f33c*>(manager);
}

static inline UnkBreakableTarget* EntryTarget(UnkUsableEntry_la9f33c* entry) {
    return *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(entry));
}

void fn_7100a9f33c(UnkUsableComponent_la9f33c* self) {
    if (!self->enabled)
        return;
    UnkSubAreaManager_la9f33c* manager = SubAreaManager();
    if (manager->area_count == 0)
        return;

    UnkSubArea* found = nullptr;
    u16 matches = 0;
    for (u32 i = 0; i < manager->area_count; i++) {
        UnkSubArea* area = AreaAt(manager, i);
        UnkUsableEntryList_la9f33c* list = AreaEntries(g_unk_7101d47310->field_0x608, 0, fn_7100fac818(area, 4));
        if (!list)
            continue;
        for (u64 j = 0; j < list->count; j++) {
            UnkBreakableTarget* target = EntryTarget(&list->data[j]);
            if (static_cast<UnkUsableKeyed_la9f33c*>(target->field_0x10)->key == self->owner->key) {
                matches++;
                found = area;
            }
        }
    }
    if (matches != 1 || !found)
        return;

    UnkUsableEntryList_la9f33c* list = AreaEntries(g_unk_7101d47310->field_0x608, 2, fn_7100fac818(found, 1));
    if (!list)
        return;
    for (u64 j = 0; j < list->count; j++) {
        UnkBreakableTarget* target = EntryTarget(&list->data[j]);
        UnkWeakTarget* object = TargetObject(target ? target->field_0x10 : nullptr);
        if (!object)
            continue;
        WeakHandle* handle = nullptr;
        if (WeakHandle** slot = object->vf_0x28()) {
            handle = *slot;
            if (!handle) {
                // A new weak handle to the object, with no count yet.
                handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
                handle->ref_count = 0;
                *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
                handle->target = object;
                AssignRef(slot, handle);
            }
        }
        AssignRef(&self->linked, handle);
    }
}
