#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkGoliathAI_7100590414 {
    void** vtable;
    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkGoliathAI_7100590414*)>(vtable[0])(this);
    }
    bool vf_0x868(void* arg) {
        return reinterpret_cast<bool (*)(UnkGoliathAI_7100590414*, void*)>(vtable[0x868 / 8])(this, arg);
    }
};
