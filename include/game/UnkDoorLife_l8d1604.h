#pragma once

// A CDoorLifeComponent as unit 1376 (tools/tu_map.py) sees it: its links to two other entities and the lists
// of theirs it joins.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CItemLifeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

struct UnkLinkedEntity_l8d1604 {
    u8 pad_0x0[0x1b8];
    base::reflection::ReflectedObject* life;  // 0x1b8
};

struct UnkLinkHandle_l8d1604 {
    u8 pad_0x0[0x10];
    UnkLinkedEntity_l8d1604* entity;  // 0x10
};

// A lazily resolved link to another entity: the key is resolved to a handle on first use.
struct UnkEntityLink_l8d1604 {
    u8 pad_0x0[0x8];
    u8 key[0x28];               // 0x8
    u32 state;                  // 0x30
    u32 pad_0x34;
    base::CountedRef handle;  // 0x38: an UnkLinkHandle_l8d1604

    void Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember ref = fn_7100353be8(key);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
    }
    // The linked entity's life component, null when there is none.
    base::reflection::ReflectedObject* Life() {
        Resolve();
        UnkLinkHandle_l8d1604* h = reinterpret_cast<UnkLinkHandle_l8d1604*>(handle.ptr);
        if (!h || !h->entity)
            return nullptr;
        return h->entity->life;
    }
};
static_assert(sizeof(UnkEntityLink_l8d1604) == 0x40, "layout");

struct UnkDoorState_l8d1604 {
    u8 pad_0x0[0x10];
    u32 id;
};

// The door's membership in another entity's list.
struct UnkJoinedList_l8d1604 {
    UnkLinkList* list;
    u8 pad_0x8[0x18 - 0x8];

    // Leaves the list it is in, if any, and joins `other`.
    void Join(UnkLinkList* other) {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
        list = other;
        fn_71002af070(other, &list);
    }
};
static_assert(sizeof(UnkJoinedList_l8d1604) == 0x18, "layout");

struct UnkDoorLife_l8d1604 {
    void** vtable;
    u8 pad_0x8[0x388 - 0x8];
    UnkEntityLink_l8d1604 links[2];  // 0x388
    u8 pad_0x408[0x430 - 0x408];
    UnkDoorState_l8d1604* current;  // 0x430: the state machine's current state
    u8 pad_0x438[0xa14 - 0x438];
    u32 field_0xa14;
    u8 pad_0xa18[0xba8 - 0xa18];
    UnkJoinedList_l8d1604 joined[2];  // 0xba8: one per link

    // vtable slot 0x140: takes the blackboard.
    void vf_0x140(CBlackboard* blackboard) {
        reinterpret_cast<void (*)(UnkDoorLife_l8d1604*, CBlackboard*)>(vtable[0x140 / 8])(this, blackboard);
    }
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d1604, current) == 0x430, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d1604, joined) == 0xba8, "layout");
