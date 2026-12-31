// CDoorLifeComponent's unit (its static initialiser is src/game_s7/fn_71008da6c0.cpp, which
// registers the CDoorLifeComponent::SState enum and the "NextState" property): fn_71008d586c sends
// a door's state machine (at +0x420, as in src/game/CWeightActivablePropComponent/fn_7100acb14c.cpp) to state 3, from
// state 1 (when forced or allowed) or 2, and can write the new state to the blackboard section of
// the current scenario.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkDoorStateMachine_l8d0250.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU1376.h"
#include "game/UnkTUProperty.h"
#include "game/UnkUsableValue_b48.h"
#include "types.h"
#include "game/UnkTypedValue.h"
#include "base/reflection/TypeObject.h"

using base::global::CStrId;

// Asks for the state `id`: unless the machine is busy, the state with that id (if any and not the
// current one) is entered at once and the request cleared.
static inline void RequestState(UnkDoorStateMachine_l8d0250* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkDoorState_l8d0250* current = self->current;
    if (!current || current->id != id) {
        if (UnkDoorState_l8d0250* next = base::FindState(self->states, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 0x7fffffff);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 0x7fffffff;
}

struct UnkDoorLife {
    u8 pad_0x0[0x40c];
    s32 field_0x40c;  // the state written to the blackboard
    u8 pad_0x410[0x10];
    UnkDoorStateMachine_l8d0250 machine;  // 0x420
    u8 pad_0x4d0[0x154];
    f32 field_0x624;
    u8 pad_0x628[0x48];
    // The component's named values: their names' ids (keys) and values, `count` of each.
    UnkUsableValue_b48* values;
    base::global::StringPoolEntry** keys;
    u32 count;
    u8 pad_0x684[0x28];
    bool field_0x6ac;
    u8 pad_0x6ad;
    bool field_0x6ae;
    u8 pad_0x6af[0x369];
    UnkGuiKeyList field_0xa18;  // the keys fn_71008d586c adds (fn_710002fd10)
};
static_assert(__builtin_offsetof(UnkDoorLife, field_0x624) == 0x624, "UnkDoorLife layout");
static_assert(__builtin_offsetof(UnkDoorLife, field_0x6ac) == 0x6ac, "UnkDoorLife layout");
static_assert(__builtin_offsetof(UnkDoorLife, field_0xa18) == 0xa18, "UnkDoorLife layout");

// The "NextState" property and the CDoorLifeComponent::SState enum (src/game_s7/fn_71008da6c0.cpp).
struct UnkEnumType;
namespace CDoorLifeComponent { enum class SState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object asm("g_type_CDoorLifeComponent_SState");

// Stores the typed value under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionValue(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name,
                                   const base::reflection::CType* type, void* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = type;
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

// The named value of the component whose name is the property's (one past the last when there is none).
static inline UnkUsableValue_b48* FindValue(UnkDoorLife* self, const UnkProperty& property) {
    u64 i = 0;
    for (; i < self->count; ++i) {
        if (self->keys[i] == property.name.data)
            break;
    }
    return &self->values[i];
}

// Sends the door to state 3, from state 1 (when `force` is set or fn_71008d5c1c allows it; else
// field_0x6ac is set) or 2; in state 3 a running timer (field_0x624) is cancelled and false
// returned. With `notify`, the state 3 is stored in the blackboard section of the current scenario
// under "NextState". A non-empty `id` is added to the list at +0xa18 first.
bool fn_71008d586c(UnkDoorLock* door, bool force, bool notify, CStrId* id) {
    UnkDoorLife* self = reinterpret_cast<UnkDoorLife*>(door);
    if (id->data != &g_string_pool->empty)
        fn_710002fd10(&self->field_0xa18, id);
    UnkDoorState_l8d0250* current = self->machine.current;
    if (!current || current->id != 3) {
        if (current) {
            switch (current->id) {
            case 1:
                if (force || IsPlayerOutsideDoorBounds(self))
                    RequestState(&self->machine, 3);
                else
                    self->field_0x6ac = true;
                break;
            case 2:
                RequestState(&self->machine, 3);
                break;
            }
        }
        if (notify) {
            UnkGameManager* gm = g_unk_7101d47310;
            CBlackboard* blackboard = &gm->field_0x968;
            self->field_0x40c = 3;
            CStrId section = fn_71011a2fbc(gm->field_0x608);
            UnkUsableValue_b48* value = FindValue(self, g_unk_7172731160);
            SetSectionValue(blackboard, section, &value->name,
                            reinterpret_cast<const base::reflection::CType*>(&base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object), &self->field_0x40c);
        }
        return true;
    }
    if (self->field_0x624 > 0.0f) {
        self->field_0x624 = -1.0f;
        self->field_0x6ae = false;
    }
    return false;
}
