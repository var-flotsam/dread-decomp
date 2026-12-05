#pragma once

// A call of a function on one of an entity's components, by name: lua_bind::SendMsgToEntity builds one from
// its arguments (the component's name, the function's name and a flag, through fn_71010c7284), writes the
// script's arguments into its stream and hands it to the entity (fn_7100233a38). A character class
// component's functions (game/ComponentFunction.h) each keep one, built when the function is read
// (fn_71011ad60c) and sent to the entity when it is created (fn_7101193f88) or reset (fn_7100d7ac18). Its
// unit (unit 2685, src/game/UnkTU2685/UnkTU2685_ValueSet_ovb0225.cpp) constructs (fn_71010c7284) and
// destroys it (fn_71010c7328). The class's name is a placeholder; the member names are inferred.
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CTypedValue.h"
#include "types.h"

struct ComponentFunction;

struct UnkCommand_b0163 {
    // The name of the component it is for, as the actor's definition names its components (the character
    // class component's own name, CActorComponentDef's +0x8, when a component function builds it).
    base::global::CStrId component;  // 0x0
    // The name of the function called (the component function's name).
    base::global::CStrId function;  // 0x8
    // The arguments as values: one per argument of the component function's parameters that is not a
    // reference ('c'), made from the parameter's type (fn_71011ad60c).
    base::global::CRntVector<base::reflection::CTypedValue> args;  // 0x10
    // The arguments as written: a copy of the component function's parameter stream, or what the script
    // writes (fn_71010bf250); rewound before each send.
    base::global::CRntFile stream;  // 0x38
    // The component function that sends it, null when a script does.
    ComponentFunction* source;  // 0x70
    // Set by the component function's reader, the script's fourth argument when a script builds it; no
    // reader of it is known.
    bool field_0x78;  // 0x78
};
static_assert(sizeof(UnkCommand_b0163) == 0x80, "UnkCommand_b0163 size");
static_assert(__builtin_offsetof(UnkCommand_b0163, stream) == 0x38, "UnkCommand_b0163::stream");
static_assert(__builtin_offsetof(UnkCommand_b0163, source) == 0x70, "UnkCommand_b0163::source");
