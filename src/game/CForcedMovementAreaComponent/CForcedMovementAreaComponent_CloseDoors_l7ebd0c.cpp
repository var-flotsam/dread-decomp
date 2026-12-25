// CForcedMovementAreaComponent's unit (1256): when the area's owner is a central unit's door, shuts it (or locks it, by
// the unit's state) once the player is past it, then switches the emmy doors' effects by whether the player is in the
// emmy zone.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkDoorList_b0193.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkForcedAreaQuery_ovb0124;
bool CForcedMovementAreaComponent_QueryNamedColliderHit(UnkForcedAreaQuery_ovb0124* self, const CStrId* name);
void fn_71007b6ca4(char* p0, u32 p1);
void fn_71008ca24c(char* p0);
bool fn_7100eef694(UnkManager* manager);

// The area's collider names: the door's and the emmy doors'.

struct UnkAreaActor_l7ebd0c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
};

struct UnkAreaDoor_l7ebd0c {
    u8 pad_0x0[0x30];
    UnkAreaActor_l7ebd0c* owner;  // 0x30
};

struct UnkAreaDoorRef_l7ebd0c {
    u8 pad_0x0[0x10];
    UnkAreaActor_l7ebd0c* actor;  // 0x10
};

struct UnkAreaUnitState_l7ebd0c {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

// A central unit: its state and its two doors.
struct UnkAreaUnit_l7ebd0c {
    u8 pad_0x0[0x40];
    UnkAreaUnitState_l7ebd0c* state;  // 0x40
    u8 pad_0x48[0x3f0];
    u8 entrance[0xc0];  // 0x438
    u8 exit[0x40];      // 0x4f8

    u32 Kind() const { return state ? state->kind : 0; }
};
static_assert(__builtin_offsetof(UnkAreaUnit_l7ebd0c, exit) == 0x4f8, "UnkAreaUnit_l7ebd0c layout");

struct UnkAreaUnitEntry_l7ebd0c {
    u8 pad_0x0[0x10];
    UnkAreaUnit_l7ebd0c* unit;  // 0x10
};

struct UnkForcedArea_l7ebd0c {
    u8 pad_0x0[0x18];
    void* owner;  // 0x18
};

struct UnkEmmyRegistryView_l7ebd0c {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
};

static inline UnkDoorRegistry_b61* Registry() {
    UnkDoorRegistry_b61* registry = g_unk_71726bee10;
    if (!registry) {
        registry = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(registry);
        g_unk_71726bee10 = registry;
    }
    return registry;
}

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// The actor a unit's door link refers to.
static inline UnkAreaDoorRef_l7ebd0c* Resolve(u8* link) {
    return *reinterpret_cast<UnkAreaDoorRef_l7ebd0c**>(fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(link)));
}

static inline UnkAreaActor_l7ebd0c* Target(u8* link) {
    UnkAreaDoorRef_l7ebd0c* ref = Resolve(link);
    return ref ? ref->actor : nullptr;
}

static inline bool IsHit(UnkForcedArea_l7ebd0c* self, CStrId name) {
    return CForcedMovementAreaComponent_QueryNamedColliderHit(reinterpret_cast<UnkForcedAreaQuery_ovb0124*>(self), &name);
}

static inline void Lock(UnkAreaDoor_l7ebd0c* door, CStrId id) {
    fn_71008d586c(reinterpret_cast<UnkDoorLock*>(door), false, false, &id);
}

// Whether the unit's door may shut: the player is on the far side of it, for the kinds that look.
static inline bool IsPast(UnkAreaDoor_l7ebd0c* door, UnkAreaUnit_l7ebd0c* unit) {
    UnkAreaActor_l7ebd0c* player = reinterpret_cast<UnkAreaActor_l7ebd0c*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return true;
    f32 door_distance = fabsf(door->owner->x - Resolve(unit->entrance)->actor->x);
    f32 player_distance = fabsf(player->x - Resolve(unit->entrance)->actor->x);
    if (unit->Kind() == 6)
        return player_distance > door_distance;
    if (unit->Kind() == 2)
        return door_distance > player_distance;
    return true;
}

void fn_71007ebd0c(UnkDoorLifeShield_b56* component) {
    UnkForcedArea_l7ebd0c* self = reinterpret_cast<UnkForcedArea_l7ebd0c*>(component);
    UnkAreaDoor_l7ebd0c* door = reinterpret_cast<UnkAreaDoor_l7ebd0c*>(fn_71004056fc(self->owner));
    UnkAreaUnit_l7ebd0c* unit =
        reinterpret_cast<UnkAreaUnit_l7ebd0c*>(fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(Registry())));
    UnkCentralUnitList* units = fn_7100772c98();
    for (UnkCentralUnitEntry **it = units->data, **end = it + units->count; it != end; ++it) {
        if (!door || !*it)
            continue;
        UnkAreaUnit_l7ebd0c* other = reinterpret_cast<UnkAreaUnitEntry_l7ebd0c*>(*it)->unit;
        if (!other)
            continue;
        if (Target(other->exit) == door->owner)
            unit = other;
    }
    if (door && unit) {
        switch (unit->Kind()) {
        case 2:
        case 3:
        case 4:
        case 6: {
            bool past = IsPast(door, unit);
            if (past & !IsHit(self, g_unk_717271fde8[0])) {
                if (void* container = fn_710043acb4(self->owner)) {
                    if (UnkCollisionObject* object =
                            fn_71008640a4(static_cast<UnkCollisionContainer*>(container), &g_unk_717271fde8[0]))
                        fn_7100d35a98(reinterpret_cast<UnkEntry*>(object), false);
                }
                if (unit->Kind() == 2 && fn_7100775348(reinterpret_cast<char*>(unit)))
                    break;
                if (unit->Kind() == 6) {
                    Lock(door, g_empty_str_id);
                    fn_71008ca24c(reinterpret_cast<char*>(door));
                } else {
                    fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(door), false, true, false);
                }
            }
            break;
        }
        }
    }

    if (fn_71007ea250(static_cast<UnkWeakTarget*>(self->owner)) &&
        reinterpret_cast<UnkEmmyRegistryView_l7ebd0c*>(g_unk_71726af0a8)->count) {
        UnkDoorList_b0193* doors = fn_71007b5d90();
        for (ReflectedObject **it = doors->items, **end = it + doors->count; it != end; ++it) {
            if (!*it)
                continue;
            ReflectedObject* effect = reinterpret_cast<UnkCentralUnitEntry*>(*it)->object;
            if (!effect || !fn_710009d50c(effect->refl_GetDynamicClass(), fn_71007b55e4()))
                continue;
            if (!IsHit(self, g_unk_717271fde8[1])) {
                bool in_zone = fn_7100eef694(SubAreaManager());  // which does not read the manager
                fn_71007b6ca4(reinterpret_cast<char*>(effect), !in_zone);
            }
        }
    }
}
