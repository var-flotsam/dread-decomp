// UnkTU1376 (the door unit; CDoorLifeComponent is a hint): sends the door's owner one of two ids for the
// "StayOpened" flag, shows or hides the door's parts, and stores the flag in the current scenario's
// blackboard section unless the door is locked open.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU372.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkWeakTarget;

// The ids sent to the owner when the flag is clear and set.

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

struct UnkDoorOwner_l8d1944 {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;
};

struct UnkDoorPart_l8d1944 {
    u64 field_0x0;
    bool visible;  // 0x8
};

struct UnkDoorLock_l8d1944 {
    u8 pad_0x0[0x11c];
    bool field_0x11c;
    u8 pad_0x11d[0x128 - 0x11d];
    bool field_0x128;
};

struct UnkDoorLifeValue_l8d1944 {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkDoorLife_l8d1944 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d1944* owner;  // 0x30
    u8 pad_0x38[0x418 - 0x38];
    bool field_0x418;
    u8 pad_0x419[0x670 - 0x419];
    UnkDoorLifeValue_l8d1944* values;  // 0x670
    u64* keys;                         // 0x678
    u32 count;                         // 0x680
    u8 pad_0x684[0x750 - 0x684];
    base::UnkCountedArray<UnkDoorPart_l8d1944*, 8> parts;  // 0x750
    u8 pad_0x794[0x9f8 - 0x794];
    UnkDoorLock_l8d1944* lock;  // 0x9f8
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d1944, lock) == 0x9f8, "layout");

struct UnkDoorLife_l8d0250;

void fn_71008d1944(UnkDoor_b0251* door, bool stay_opened) {
    UnkDoorLife_l8d1944* self = reinterpret_cast<UnkDoorLife_l8d1944*>(door);
    bool value = stay_opened;
    void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner));
    if (!target)
        return;
    fn_71009c0f1c(target, (stay_opened ? g_unk_7172731778[1] : g_unk_7172731778[0]).data->Key());

    bool shown = fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(self));
    for (UnkDoorPart_l8d1944* part : self->parts)
        part->visible = shown && !stay_opened;

    if ((!self->field_0x418 || self->lock->field_0x128) && self->lock->field_0x11c && self->owner->field_0x1b4)
        return;

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)g_unk_7172731110.name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    UnkDoorLifeValue_l8d1944* values = self->values;
    SetSectionBool(blackboard, section_id, &values[index].name, &value);
}
