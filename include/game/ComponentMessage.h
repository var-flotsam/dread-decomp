#pragma once

// A message to one of an entity's components, or to all of them: it names a component and a function or
// property, carries arguments, and says whether the value is set or read. The entity hands it to the named
// component (fn_7100233a38): to the component's reflected function of that name when it has one, else to the
// component's property handler (the component vtable's slot at +0xc8, e.g. CComponent's fn_71010c4250), which
// sets the named property from the stream or writes its value there. lua_bind::SendMsgToEntity builds one from
// a script's arguments (fn_71010c7284) and sends it; a character class component's functions
// (game/ComponentFunction.h) each keep one, built when the function is read (fn_71011ad60c) and sent when an
// entity is created (fn_7101193f88) or reset (fn_7100d7ac18). Its unit (unit 2685,
// src/game/UnkTU2685/UnkTU2685_ValueSet_ovb0225.cpp) constructs (fn_71010c7284) and destroys it
// (fn_71010c7328). The class's name is inferred, from the Lua binding that sends one ("SendMsgToEntity");
// the member names are inferred.
//
// Names, layouts and comments in this file: (checked #1412)
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CTypedValue.h"
#include "types.h"

struct ComponentFunction;

struct ComponentMessage {
    // The name of the component it is for, as the actor's definition names its components (the character
    // class component's own name, CActorComponentDef's +0x8, when a component function builds it); empty
    // for every component, each through its property handler only.
    base::global::CStrId component;  // 0x0
    // The name of the function called, or of the property set or read (the component function's name).
    base::global::CStrId function;  // 0x8
    // The arguments as values: one per parameter of the component function, except those of kind 'c' (the
    // letter fn_7100094cf0 gives SCustomData for), made from the parameter's type (fn_71011ad60c). None when
    // a script sends it.
    base::global::CRntVector<base::reflection::CTypedValue> args;  // 0x10
    // The arguments as written: a copy of the component function's parameter stream, or what the script
    // writes (fn_71010bf250); rewound before each send. A property handler reads a set's value from it or
    // writes a read's value to it.
    base::global::CRntFile stream;  // 0x38
    // The component function that sends it, null when a script does.
    ComponentFunction* source;  // 0x70
    // Whether the property is set from the stream (true) or its value written to the stream (false): the
    // component property handlers test it (CComponent's fn_71010c4250, CLifeComponent's fn_71011608b4,
    // CMovementComponent's fn_71010d3508). A component function's reader sets it; a script passes it as
    // SendMsgToEntity's fourth argument.
    bool set;  // 0x78
};
static_assert(sizeof(ComponentMessage) == 0x80, "ComponentMessage size");
static_assert(__builtin_offsetof(ComponentMessage, stream) == 0x38, "ComponentMessage::stream");
static_assert(__builtin_offsetof(ComponentMessage, source) == 0x70, "ComponentMessage::source");
static_assert(__builtin_offsetof(ComponentMessage, set) == 0x78, "ComponentMessage::set");
