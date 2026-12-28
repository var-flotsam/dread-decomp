#pragma once

// A function of a character class component (an element of CCharClassComponent::functions, 0x98 bytes): a call
// the component's definition makes on the entity's component of the same name when the entity is created
// or reset. mercury-engine-data-structures reads the same record from a character class file (each
// component's "functions": a name, two flags and the parameters by name), which gives the members `name`
// and `params`; the class's name and the other members' names are inferred. Read from the file by
// fn_71011ad60c (unit 2742), made empty by fn_71011ad29c (CCharClassComponent's unit, 2741) and destroyed by
// fn_71011ad580 (src/game/UnkTU2742/UnkTU2742_CharEntry_ovb0216.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/ComponentMessage.h"
#include "types.h"

struct PropertyBag;  // game/PropertyBag.h

struct ComponentFunction {
    // The function's name, read from the file; the message's function.
    base::global::CStrId name;  // 0x0
    // Its parameters by name, read into a bag the function owns (fn_71011adbb8); the destructor destroys
    // and frees it.
    PropertyBag* params;  // 0x8
    // Read from the file. When clear, an entity's reset sends the message (fn_7100d7ac18, in CEntity's unit:
    // it clears the entity's state, copies its character class's values again and counts the resets).
    bool not_on_reset;  // 0x10
    // Read from the file. When clear, the creation of an entity from a character class (fn_7101193f88)
    // sends the message.
    bool not_on_create;  // 0x11
    // Where the message's stream is rewound to before each send (both senders); the reader sets 0.
    u32 stream_start;  // 0x14
    // The call itself, built by the reader: the component's name, this function's name, its parameters
    // as values and as a stream, this function as the source, and set.
    ComponentMessage message;  // 0x18
};
static_assert(sizeof(ComponentFunction) == 0x98, "ComponentFunction size");
static_assert(__builtin_offsetof(ComponentFunction, stream_start) == 0x14, "ComponentFunction::stream_start");
static_assert(__builtin_offsetof(ComponentFunction, message) == 0x18, "ComponentFunction::message");
