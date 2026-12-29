#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

// What the entries of the sub-area manager's list at +0x930 point to at +0x10.
struct UnkObjB_b189 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();  // flags
    u8 pad_0x8[0x18];
    base::global::CStrId field_0x20;  // the id fn_7100ee2d84 finds a sub-area by
    u8 pad_0x28[0x130];
    UnkShape_ee29a0* field_0x158;
};
static_assert(__builtin_offsetof(UnkObjB_b189, field_0x158) == 0x158, "UnkObjB_b189 layout");
