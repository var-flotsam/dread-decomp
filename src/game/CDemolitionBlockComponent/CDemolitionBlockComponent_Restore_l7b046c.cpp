// CDemolitionBlockComponent's unit (tools/tu_map.py 1211): restores the block from the blackboard. Reads the
// stored "used" flag of the current scenario's section; a used block is activated again and its owner told an id
// and disabled, an unused one has the objects of its two lists told an id and disabled or enabled.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "game/CBlackboard.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkLink_71007b0e04.h"
#include "game/UnkTU341.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

struct UnkDemolitionBlock_l7b0948;
bool fn_71007b0948(UnkDemolitionBlock_l7b0948* self);

struct UnkDemolitionLinkRef_l7b046c : base::RefCounted {
    void* object;  // 0x10
};

struct UnkDemolitionBlock_l7b046c {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x90 - 0x38];
    UnkStrIdTable properties;  // 0x90
    bool used;                 // 0xb8
    bool field_0xb9;           // 0xb9
    u8 pad_0xba[0xe0 - 0xba];
    UnkLinkList_71007b0e04 enabled_list;  // 0xe0
    u8 pad_0xec[0x108 - 0xec];
    UnkLinkList_71007b0e04 disabled_list;  // 0x108
};
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b046c, properties) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b046c, used) == 0xb8, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b046c, enabled_list) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b046c, disabled_list) == 0x108, "layout");

// The object of the list's entry, its handle fetched on first use.
static inline void* LinkObject(UnkLinkList_71007b0e04* list, u32 index) {
    UnkAccessLink_la6e354* link = fn_71007b0e04(list, index);
    if (link->state == 1) {
        {
            base::UnkRefPtrMember fetched = fn_7100353be8(link->source);
            fn_710031d208(&link->handle, reinterpret_cast<const base::CountedRef*>(&fetched));
        }
        link->state = 2;
    }
    if (base::RefCounted* ref = link->handle.ptr)
        return static_cast<UnkDemolitionLinkRef_l7b046c*>(ref)->object;
    return nullptr;
}

// Has the object's target start what it keeps under the id.
static inline void StartOnObject(void* object, u64 id) {
    if (void* target = fn_71002b3b84(static_cast<UnkWeakTarget*>(object))) {
        if (void* source = fn_71009c0e24(target, id))
            fn_71009bfda8(static_cast<UnkOwner*>(target), static_cast<UnkSource*>(source));
    }
}

// The two ids that come with an activation, empty here.
struct UnkActivationIds_l7b046c {
    CStrId first;
    CStrId second;
};

// Activates the block; the ids are not used.
static inline void Activate(UnkDemolitionBlock_l7b046c* self, const UnkActivationIds_l7b046c&) {
    fn_71007b0948(reinterpret_cast<UnkDemolitionBlock_l7b0948*>(self));
}

// Reads the block's "used" flag from the current scenario's section.
static inline void ReadUsed(UnkDemolitionBlock_l7b046c* self, UnkGameManager* manager) {
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    u64 index = 0;
    u32 count = self->properties.count;
    if (count) {
        CStrId* keys = self->properties.keys;
        for (; index != count; ++index) {
            if (keys[index].data == g_unk_717271a040.name.data)
                break;
        }
    }
    UnkStrIdTableValue* values = self->properties.values;
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id))
        fn_710006d11c(section, reinterpret_cast<const CStrId*>(&values[index].id), &self->used);
}

// CLEANUP(steering): barrier: keeps the load of g_string_pool that starts the unused id's construction
void fn_71007b046c(UnkDemolitionBlock_l7b046c* self) {
    self->used = false;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x608) {
        ReadUsed(self, manager);
        self->field_0xb9 = !self->used;
        if (self->used) {
            // Keeps the pool read afresh here instead of carried over from the section id's release.
            asm volatile("" : : : "memory");
            {
                UnkActivationIds_l7b046c ids = {CStrId(base::global::StrIdInline(), nullptr, false), ids.first};
                Activate(self, ids);
            }
            StartOnObject(self->owner, 0xb15b31b835c17820);
            fn_7100232864(reinterpret_cast<UnkEntityState*>(self->owner), false);
            return;
        }
    } else {
        self->field_0xb9 = true;
    }
    for (u32 i = 0; i < self->enabled_list.count; ++i) {
        StartOnObject(LinkObject(&self->enabled_list, i), 0xb15b31b835c17820);
        fn_7100232864(static_cast<UnkEntityState*>(LinkObject(&self->enabled_list, i)), false);
    }
    for (u32 i = 0; i < self->disabled_list.count; ++i) {
        StartOnObject(LinkObject(&self->disabled_list, i), 0x13ae275a1bcd6558);
        fn_7100232864(static_cast<UnkEntityState*>(LinkObject(&self->disabled_list, i)), true);
    }
}
