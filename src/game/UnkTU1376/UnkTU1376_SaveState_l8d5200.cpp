// CDoorLifeComponent's unit (1376): writes the door's state into its scenario blackboard section, then asks the
// state machine for state 1 or 2 and refreshes the door's cue.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game/UnkSmRequest_A5_b73.h"
#include "base/global/CStrId.h"
#include "base/reflection/TypeObject.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU39.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkEnumType;
namespace CDoorLifeComponent { enum class SState : u32; }
template <> UnkEnumType base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object asm("g_type_CDoorLifeComponent_SState");

struct UnkDoorName_l8d5200 {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkDoorOwner_l8d5200 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
};

struct UnkDoorLife_l8d5200 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d5200* owner;  // 0x30
    u8 pad_0x38[0x40c - 0x38];
    s32 state;  // 0x40c
    u8 pad_0x410[0x418 - 0x410];
    bool field_0x418;
    u8 pad_0x419[7];
    UnkSmMachine_A5_b73 machine;  // 0x420
    u8 pad_0x4d0[0x670 - 0x4d0];
    UnkDoorName_l8d5200* values;  // 0x670
    u64* keys;                    // 0x678
    u32 count;                    // 0x680
    u8 pad_0x684[0xaf8 - 0x684];
    u8 timer[8];  // 0xaf8
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d5200, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d5200, timer) == 0xaf8, "layout");

static inline u64 IndexOf(UnkDoorLife_l8d5200* self, const UnkProperty& property) {
    u64 i = 0;
    u32 n = self->count;
    if (n) {
        u64* k = self->keys;
        u64 key = (u64)property.name.data;
        for (; i != n; ++i) {
            if (k[i] == key)
                break;
        }
    }
    return i;
}

static inline bool OpenDoor(UnkDoorLife_l8d5200* self, CStrId id) {
    return fn_71008d564c(reinterpret_cast<UnkDoorLock*>(self), 1, &id);
}

// CLEANUP(steering): barrier: RequestState_A5_b73's, which keeps its two exits apart.
bool fn_71008d5200(void* object) {
    UnkDoorLife_l8d5200* self = static_cast<UnkDoorLife_l8d5200*>(object);
    OpenDoor(self, CStrId::Empty());
    UnkDoorOwner_l8d5200* owner = self->owner;
    if (owner->field_0x1b4 && (!owner->field_0x1b0 || owner->field_0x1a8))
        return true;

    UnkGameManager* manager = g_unk_7101d47310;
    self->state = 0x7fffffff;
    CBlackboard* blackboard = &manager->field_0x968;
    {
        UnkTypedValue typed;
        CStrId id = fn_71011a2fbc(manager->field_0x608);
        u64 index = IndexOf(self, g_unk_7172731160);
        UnkDoorName_l8d5200* name = &self->values[index];
        if (CBlackboard::CSection* section = fn_71010472e0(blackboard, id)) {
            if (!blackboard->field_0xe8) {
                typed.type = reinterpret_cast<const base::reflection::CType*>(
                    &base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object);
                typed.value = &self->state;
                fn_7100332c80(section, &name->name, &typed);
            }
        }
    }
    bool flag = false;
    CBlackboard::CSection* section;
    {
        CStrId id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
        section = fn_71010472e0(blackboard, id);
    }
    if (section) {
        u64 index = IndexOf(self, g_unk_71727310c0);
        fn_710006d11c(section, reinterpret_cast<const CStrId*>(&self->values[index].name), &flag);
    }
    if (flag && (self->field_0x418 || fn_710002fb70(self->timer))) {
        RequestState_A5_b73<15, 0x7fffffff>(&self->machine, 1);
        fn_71008d1944(reinterpret_cast<UnkDoor_b0251*>(self), true);
    } else {
        RequestState_A5_b73<15, 0x7fffffff>(&self->machine, 2);
        fn_71008d1944(reinterpret_cast<UnkDoor_b0251*>(self), false);
    }
    return true;
}
