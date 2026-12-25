// CCharClassSetCurrentCubemapIntensityEvent's unit: applies the event's cubemap intensity either to the
// cubemap lights of the one sub-area that holds the actor (enabled) or to the actor's own cubemap component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCubeMapComponent.h"
#include "game/CElectricGeneratorComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CScenario.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU365.h"

struct UnkEntry_lbd1b30 {
    u8 pad_0x0[0x40];
};

struct UnkEntryList_lbd1b30 {
    UnkEntry_lbd1b30* data;
    u32 count;
};

struct UnkKeyed_lbd1b30 {
    u8 pad_0x0[0x30];
    void* key;
};

struct UnkSubAreaManager_lbd1b30 {
    u8 pad_0x0[0x860];
    u8 areas[8];
    u32 area_count;
};

struct UnkEventActor_lbd1b30 {
    UnkKeyed_lbd1b30* actor;
};

struct UnkIntensityEvent_lbd1b30 {
    u8 pad_0x0[0xc];
    f32 intensity;
    f32 duration;
    u8 pad_0x14;
    bool bInSameSubareaEntity;
};

// A cubemap host: whether it is switched on.
struct UnkCubeHost_lbd1b30 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    u8 field_0x1b0;
    u8 pad_0x1b1[3];
    u8 field_0x1b4;
};

struct UnkCubeNode_lbd1b30 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkCubeHost_lbd1b30* host;
    const base::reflection::CType* GetType() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkCubeNode_lbd1b30*)>(vtable[0])(this);
    }
};

struct UnkCubeSlot_lbd1b30 {
    u8 pad_0x0[0x10];
    UnkCubeNode_lbd1b30* node;
};

struct UnkCubeNodeList_lbd1b30 {
    UnkCubeSlot_lbd1b30** data;
    u32 count;
};

struct UnkOwnerSlot_lbd1b30 {
    u8 pad_0x0[0x10];
    UnkCubeNode_lbd1b30* node;
};

struct UnkOwnerView_lbd1b30 {
    u8 pad_0x0[0x510];
    UnkOwnerSlot_lbd1b30* slot;
};

struct UnkScenarioKey_ovb0032;
struct UnkScenarioLayer_ovb0032;

UnkCubeNodeList_lbd1b30* fn_710079f8b0();

static inline bool IsOn(UnkCubeHost_lbd1b30* host) {
    return host->field_0x1b4 && (!host->field_0x1b0 || host->field_0x1a8);
}

static inline UnkEntryList_lbd1b30* AreaEntries(UnkGameManagerSub_0x608* points, u32 kind,
                                                const base::global::CStrId* id) {
    return static_cast<UnkEntryList_lbd1b30*>(fn_71011a3234(reinterpret_cast<UnkScenarioLayer_ovb0032*>(points), kind,
                                                            reinterpret_cast<UnkScenarioKey_ovb0032* const*>(id)));
}

static inline UnkSubArea* AreaAt(UnkSubAreaManager_lbd1b30* manager, u32 index) {
    return reinterpret_cast<UnkSubArea*>(fn_7100a7cd10(
        reinterpret_cast<base::global::CRntVector<UnkGeneratorRecord_ovb0120>*>(manager->areas), index));
}

static inline UnkSubAreaManager_lbd1b30* SubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_lbd1b30*>(manager);
}

static inline UnkBreakableTarget* EntryTarget(UnkEntry_lbd1b30* entry) {
    return *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(entry));
}

struct UnkTargetView_lbd1b30 {
    u8 pad_0x0[0x10];
    void* object;
};

void fn_7100bd1b30(UnkIntensityEvent_lbd1b30* self, UnkEventActor_lbd1b30* event) {
    if (self->bInSameSubareaEntity) {
        UnkSubAreaManager_lbd1b30* manager = SubAreaManager();
        UnkSubArea* found = nullptr;
        u16 matches = 0;
        for (u32 i = 0; i < manager->area_count; i++) {
            UnkSubArea* area = AreaAt(manager, i);
            UnkEntryList_lbd1b30* list = AreaEntries(g_unk_7101d47310->field_0x608, 0, fn_7100fac818(area, 4));
            if (!list)
                continue;
            for (u64 j = 0; j < list->count; j++) {
                UnkBreakableTarget* target = EntryTarget(&list->data[j]);
                if (!target)
                    continue;
                void* object = reinterpret_cast<UnkTargetView_lbd1b30*>(target)->object;
                if (!object)
                    continue;
                if (static_cast<UnkKeyed_lbd1b30*>(object)->key == event->actor->key) {
                    matches++;
                    found = area;
                }
            }
        }
        fn_7100deac04(g_unk_7101d47310);
        if (matches != 1 || !found)
            return;

        UnkEntryList_lbd1b30* list = AreaEntries(g_unk_7101d47310->field_0x608, 2, fn_7100fac818(found, 1));
        if (!list)
            return;
        for (u64 j = 0; j < list->count; j++) {
            UnkBreakableTarget* target = EntryTarget(&list->data[j]);
            void* object = target ? reinterpret_cast<UnkTargetView_lbd1b30*>(target)->object : nullptr;
            UnkLight_la7d13c* light = fn_7100a7cfc4(object);
            if (!light)
                continue;
            UnkCubeHost_lbd1b30* host = static_cast<UnkCubeHost_lbd1b30*>(object);
            f32 duration = self->duration;
            f32 fade = IsOn(host) ? duration : 0.0f;
            fn_710079fc24(light, false, self->intensity, fade);
        }
        return;
    }

    UnkOwnerView_lbd1b30* owner = reinterpret_cast<UnkOwnerView_lbd1b30*>(
        fn_71007cfd8c(reinterpret_cast<UnkSmartObjectActor*>(event->actor)));
    if (owner && owner->slot && owner->slot->node) {
        fn_710079fc24(reinterpret_cast<UnkLight_la7d13c*>(owner->slot->node), false, self->intensity,
                      self->duration);
        return;
    }

    UnkCubeNodeList_lbd1b30* nodes = fn_710079f8b0();
    UnkCubeSlot_lbd1b30** end = nodes->data + nodes->count;
    for (UnkCubeSlot_lbd1b30** it = nodes->data; it != end; ++it) {
        UnkCubeSlot_lbd1b30* slot = *it;
        UnkCubeNode_lbd1b30* node = slot ? slot->node : nullptr;
        UnkCubeHost_lbd1b30* host = node->host;
        if (!host || !host->field_0x1b4)
            continue;
        if (host->field_0x1b0 ? !(node && host->field_0x1a8) : !node)
            continue;
        if (fn_710009d50c(node->GetType(), fn_710079d3b0()))
            fn_710079fc24(reinterpret_cast<UnkLight_la7d13c*>(node), false, self->intensity, self->duration);
    }
}
