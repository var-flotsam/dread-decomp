#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// Another view of base::reflection::CFunction (base/reflection/ReflectedAttributes.h), up to its Invoke (slot 2), with
// a third argument.
struct UnkFunction_71000e78e0 {
    virtual void vf_0x0() {}
    virtual void vf_0x8() {}
    virtual base::reflection::UnkReflValue vf_0x10(const void* obj_ref, const void* args, u32 flags) = 0;
};

// Another view of base::reflection::CVariable (base/reflection/ReflectedAttributes.h), up to its getter.
struct UnkReflField {
    u8 pad_0x0[8];
    u32 offset;
    const base::reflection::CType* type;
    UnkFunction_71000e78e0* accessor;
};
