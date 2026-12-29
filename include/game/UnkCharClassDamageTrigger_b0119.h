#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1370.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGooplotRequest_b63a3;
struct UnkBase_71003cc474;
struct UnkDamageOwner_b0119;
struct UnkPlayer;

struct UnkDamageRequest_b0119 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x11];
    bool field_0x21;
    u8 pad_0x22[0x7];
    bool field_0x29;
    u8 pad_0x2a[0xce];
    f32 field_0xf8;
    u8 pad_0xfc[0x4];

    UnkDamageRequest_b0119(const UnkDamageRequest_b0119& other) {
        fn_71008c1090(reinterpret_cast<UnkGooplotRequest_b63a3*>(this),
                      reinterpret_cast<const UnkGooplotRequest_b63a3*>(&other));
    }
    ~UnkDamageRequest_b0119() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkDamageRequest_b0119) == 0x100, "UnkDamageRequest_b0119 size");

struct UnkCharClassDamageTrigger_b0119 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkDamageOwner_b0119* owner;  // 0x30
    u8 pad_0x38[0x980];
    s32 state;  // 0x9b8
    u8 pad_0x9bc[0x104];
    UnkDamageRequest_b0119 request;  // 0xac0
    f32 cooldown;  // 0xbc0
    u8 pad_0xbc4[0x4];
    u32 interval;  // 0xbc8
    u8 pad_0xbcc[0x4];
    f32 field_0xbd0;
    f32 field_0xbd4;
    f32 delay;      // 0xbd8
    f32 hit_timer;  // 0xbdc
    bool field_0xbe0;

    bool vf_0x1e8() { return reinterpret_cast<bool (*)(UnkCharClassDamageTrigger_b0119*)>(vtable[0x1e8 / 8])(this); }
    void vf_0x1f0() { reinterpret_cast<void (*)(UnkCharClassDamageTrigger_b0119*)>(vtable[0x1f0 / 8])(this); }
    void vf_0x1f8(UnkPlayer* player) {
        reinterpret_cast<void (*)(UnkCharClassDamageTrigger_b0119*, UnkPlayer*)>(vtable[0x1f8 / 8])(this, player);
    }
};
