#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/GUI/UnkGuiObjectSub_0x118.h"
#include "types.h"

struct UnkWordBlock_7100b364dc {
    s32 field_0x0;
};

struct UnkPointerBlock_7100b364dc {
    UnkWordBlock_7100b364dc* field_0x0;
    u8 pad_0x8[9];
    bool field_0x11;
};

struct UnkGuiObject_7100b364dc {
    virtual const base::reflection::CClass* GetClass();
    u8 pad_0x8[0x28];
    UnkPointerBlock_7100b364dc* field_0x30;

    UnkGuiObjectSub_0x118* vf_0x1f8() {
        using Fn = UnkGuiObjectSub_0x118* (*)(UnkGuiObject_7100b364dc*);
        return (*reinterpret_cast<Fn**>(this))[0x1f8 / 8](this);
    }
};
