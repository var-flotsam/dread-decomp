#pragma once

// UnkActor_71003b4718: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "types.h"

struct UnkActor_71003b4718 {
    void** vtable;
    const base::reflection::CClass* vf_0x0() { return reinterpret_cast<const base::reflection::CClass* (*)(UnkActor_71003b4718*)>(vtable[0])(this); }
};
