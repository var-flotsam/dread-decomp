#pragma once

// The records of CCollisionComponent's array at +0x48 and their objects, as fn_7100864374 collects them
// (game/UnkCollisionRecord.h describes the same record with its ids).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCollisionShape_l864374 {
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
    virtual u32 vf_0x58();
    u8 unk_0x8[0x62];
    bool enabled;  // 0x6a
};

struct UnkCollisionRecord_l864374 {
    u8 unk_0x0[0x18];
    bool dirty;  // 0x18
    u8 unk_0x19[0xf];
    UnkCollisionShape_l864374* object;  // 0x28
};
static_assert(sizeof(UnkCollisionRecord_l864374) == 0x30, "record size");
