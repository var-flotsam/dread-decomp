#pragma once

// The AI component of an actor (the slot at +0x240 of game/UnkActor.h, whose class the callers
// test against the *AIComponent getters; tools/tu_map.py puts fn_71010fccf8 in the unit it names
// after CAIComponent) as the hand-written callers see it: a component with its owner actor at
// +0x30, like the other components of game_s2. Only the members the callers share are spelled
// out; the names and the layout are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkActor.h"
#include "game/UnkCopy.h"
#include "types.h"

namespace base {
namespace reflection {
class CClass;
}  // namespace reflection
}  // namespace base

// What fn_71010fa828 (src/game/UnkTU2702/fn_71010fa828.cpp, which defines it) asks for the range a
// value of the component is kept in.
struct UnkAIRangeSource;


// Its first virtual returns its reflected class (src/game/behaviortree/CRinkaShootAction/fn_7100402ee4.cpp
// tests it against the central unit AI component's). The size is CAIComponent's (its reflected type).
struct UnkAIComponent {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x28];
    UnkActor* field_0x30;  // the owner actor
    u8 pad_0x38[0x1610 - 0x38];
    UnkAIRangeSource* field_0x1610;
    u8 pad_0x1618[0x14678 - 0x1618];
    // A word and the 12 bytes after it: the follow-path actions of the behaviour tree (fn_7100387680,
    // fn_71003dd084, fn_710060e888) store an id from a path record and the 12 bytes at +0x40 of the
    // owner's +0x1f0 (game/UnkSource.h) there; CGroundShockerAIComponent's fn_71005a5488 stores -1 and
    // a direction along x.
    UnkCopy field_0x14678;
    u8 pad_0x14688[0x4];
    f32 field_0x1468c;  // a value fn_71010fa828 keeps between the two edges below, when they are set
    f32 field_0x14690;  // the lower edge (-1 when none)
    f32 field_0x14694;  // the upper edge (-1 when none)
    u8 pad_0x14698[0x146b0 - 0x14698];
};
static_assert(__builtin_offsetof(UnkAIComponent, field_0x30) == 0x30, "UnkAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkAIComponent, field_0x1610) == 0x1610, "UnkAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkAIComponent, field_0x14678) == 0x14678, "UnkAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkAIComponent, field_0x1468c) == 0x1468c, "UnkAIComponent placeholder layout");
static_assert(sizeof(UnkAIComponent) == 0x146b0, "UnkAIComponent placeholder layout");

// The owner's slot at +0x298 as fn_71010fccf8's callers see it: the object that fn_71006f4b0c
// (game_s2/UnkParams.h, in the unit tools/tu_map.py names after CAINavigationComponent) takes
// parameter blocks for, and that three game_s2 files hand to it straight from the actor. Its
// +0x30 is the owner actor too; the callers read a record list through its +0xb0.
struct UnkNavigation {
    u8 pad_0x0[0xb0];
    void* field_0xb0;  // the record list: +0x0 of it is the list, +0x10 of that its first record
};
static_assert(__builtin_offsetof(UnkNavigation, field_0xb0) == 0xb0, "UnkNavigation placeholder layout");

// The navigation object of the AI component's owner: the actor's slot at +0x298 (null when the
// actor has none), reached through the component's owner pointer at +0x30. The definition is
// generated (src/lifted/).
UnkNavigation* fn_71010fccf8(UnkAIComponent* self);
