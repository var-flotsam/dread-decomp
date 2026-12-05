// UnkTU1376 (CDoorLifeComponent's unit): fn_71008d5200 re-reads the door's saved state from the game manager's
// blackboard, stores the door's state under its section, then asks the state machine for state 1 or 2 and
// refreshes the door's cue. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/TypeObject.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU39.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkEnumType;
namespace CDoorLifeComponent { enum class SState : u32; }
template <> UnkEnumType base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object asm("g_unk_7172731200");

struct UnkDoorMachine_l8d5200;

struct UnkDoorState_l8d5200 {
    void** vtable;
    UnkDoorMachine_l8d5200* machine;
    u32 id;

    void Enter(u32 previous_id) {
        reinterpret_cast<void (*)(UnkDoorState_l8d5200*, u32)>(vtable[0x10 / 8])(this, previous_id);
    }
    void Leave(u32 next_id) {
        reinterpret_cast<void (*)(UnkDoorState_l8d5200*, u32)>(vtable[0x18 / 8])(this, next_id);
    }
};

static const u32 kNoState_l8d5200 = 0x7fffffff;

struct UnkDoorMachine_l8d5200 {
    void** vtable;
    void* owner;
    UnkDoorState_l8d5200* current;
    UnkDoorState_l8d5200* previous;
    u32 count;
    u32 states[0x20];
    UnkDoorState_l8d5200** States() { return reinterpret_cast<UnkDoorState_l8d5200**>(states); }
    u32 requested;
    bool locked;
    u8 pad_0xa9[0xb0 - 0xa9];

    void OnEntered(UnkDoorState_l8d5200* from, UnkDoorState_l8d5200* to) {
        reinterpret_cast<void (*)(UnkDoorMachine_l8d5200*, UnkDoorState_l8d5200*, UnkDoorState_l8d5200*)>(
            vtable[0x20 / 8])(this, from, to);
    }
    void OnLeaving(UnkDoorState_l8d5200* from, UnkDoorState_l8d5200* to) {
        reinterpret_cast<void (*)(UnkDoorMachine_l8d5200*, UnkDoorState_l8d5200*, UnkDoorState_l8d5200*)>(
            vtable[0x28 / 8])(this, from, to);
    }

    void ChangeTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkDoorState_l8d5200* next = FindStateById(States(), count, id);
        if (!next)
            return;
        if (current) {
            current->Leave(id);
            OnLeaving(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : kNoState_l8d5200);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        requested = id;
        if (locked)
            return;
        ChangeTo(id);
        requested = kNoState_l8d5200;
    }
};
static_assert(sizeof(UnkDoorMachine_l8d5200) == 0xb0, "layout");

struct UnkDoorNameValue_l8d5200 {
    union {
        CStrId id;
        UnkPropertyName name;
    };
    u64 field_0x8;
};

struct UnkDoorOwner_l8d5200 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    u8 field_0x1b0;
    u8 pad_0x1b1[3];
    u8 field_0x1b4;
};

struct UnkDoor_b0251;

struct UnkDoorRefresh_l8d5200 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d5200* owner;
    u8 pad_0x38[0x40c - 0x38];
    s32 field_0x40c;
    u8 pad_0x410[0x418 - 0x410];
    bool field_0x418;
    u8 pad_0x419[0x420 - 0x419];
    UnkDoorMachine_l8d5200 machine;
    u8 pad_0x4d0[0x670 - 0x4d0];
    UnkDoorNameValue_l8d5200* values;
    u64* keys;
    u32 count;
    u8 pad_0x684[0xaf8 - 0x684];
    u8 timer[0xb0];

    UnkDoorNameValue_l8d5200* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};
static_assert(__builtin_offsetof(UnkDoorRefresh_l8d5200, timer) == 0xaf8, "layout");

bool fn_71008d5200(UnkDoorRefresh_l8d5200* self) {
    {
        CStrId none = CStrId::Empty();
        fn_71008d564c(reinterpret_cast<UnkDoorLock*>(self), 1, &none);
    }
    UnkDoorOwner_l8d5200* owner = self->owner;
    if (owner->field_0x1b4 && (!owner->field_0x1b0 || owner->field_0x1a8))
        return true;

    UnkGameManager* manager = g_unk_7101d47310;
    self->field_0x40c = 0x7fffffff;
    CBlackboard* blackboard = &manager->field_0x968;
    {
        UnkTypedValue tv;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        UnkDoorNameValue_l8d5200* name = self->Find(g_unk_7172731160);
        if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section_id)) {
            if (!blackboard->field_0xe8) {
                tv.type = reinterpret_cast<const base::reflection::CType*>(&base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object);
                tv.value = &self->field_0x40c;
                fn_7100332c80(s, &name->name, &tv);
            }
        }
    }
    bool flag = false;
    {
        CStrId section_id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
        if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section_id)) {
            UnkDoorNameValue_l8d5200* name = self->Find(g_unk_71727310c0);
            fn_710006d11c(s, &name->id, &flag);
        }
    }
    bool on;
    if (flag && (self->field_0x418 || fn_710002fb70(self->timer))) {
        self->machine.Request(1);
        on = true;
    } else {
        self->machine.Request(2);
        on = false;
    }
    fn_71008d1944(reinterpret_cast<UnkDoor_b0251*>(self), on);
    return true;
}
