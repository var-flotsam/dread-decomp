#pragma once

// CYamplotXAIComponent as its unit's functions see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkActor.h"
#include "types.h"

class CCharClassYamplotXAIComponent;

// An attack held inside the AI component.
struct UnkYamplotAttackSlot_l6efc80 {
    u8 data[0x30];
};

struct UnkYamplotXAI_l6efc80 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x1108];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 params[8];  // 0x1168, the attack parameters
    u8 pad_0x1170[0xae];
    bool can_attack;  // 0x121e
    u8 pad_0x121f[0x381];
    void* field_0x15a0;
    void (*field_0x15a8)();
    u8 pad_0x15b0[0x68];
    base::reflection::UnkCastRegisterList field_0x1618;
    u8 pad_0x1624[0x130a4];
    UnkYamplotAttackSlot_l6efc80 bite;  // 0x146c8
    UnkYamplotAttackSlot_l6efc80 step;  // 0x146f8
    CCharClassYamplotXAIComponent* field_0x14728;
    u8 pad_0x14730[0x198];
    u32 attack_kind;  // 0x148c8

    void vf_0x220(bool value) {
        reinterpret_cast<void (*)(UnkYamplotXAI_l6efc80*, bool)>(vtable[0x220 / 8])(this, value);
    }
};
static_assert(__builtin_offsetof(UnkYamplotXAI_l6efc80, can_attack) == 0x121e, "layout");
static_assert(__builtin_offsetof(UnkYamplotXAI_l6efc80, bite) == 0x146c8, "layout");
static_assert(__builtin_offsetof(UnkYamplotXAI_l6efc80, attack_kind) == 0x148c8, "layout");
