#pragma once

// CPlayerLifeComponent (tools/tu_map.py unit 2716) as its life, timing and death functions read it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkActor;
struct UnkInventory;
struct UnkLifeMessage_ovb0049;

struct UnkLifeTarget_ovb0049 {
    void** vtable;
    void vf_0x1e8(bool value) {
        reinterpret_cast<void (*)(UnkLifeTarget_ovb0049*, bool)>(vtable[0x1e8 / 8])(this, value);
    }
};

struct UnkPlayerLifeActor_ovb0049 {
    u8 pad_0x0[0x200];
    UnkLifeTarget_ovb0049* field_0x200;
    u8 pad_0x208[0x20];
    base::reflection::ReflectedObject* model_updater;  // 0x228
    u8 pad_0x230[0x40];
    UnkInventory* inventory;  // 0x270
};

struct UnkPlayerLifeOwner_ovb0049 {
    u8 pad_0x0[0xa4];
    f32 field_0xa4;
};

struct UnkPlayerLife_ovb0049 {
    char* vtable;
    u8 pad_0x8[0x28];
    UnkPlayerLifeActor_ovb0049* actor;  // 0x30
    u8 pad_0x38[0x18];
    f32 max_life;  // 0x50
    f32 life;      // 0x54
    u8 pad_0x58[0xc];
    bool field_0x64;
    u8 pad_0x65[0x7];
    bool field_0x6c;
    u8 pad_0x6d[0x3];
    s32 state;  // 0x70
    u8 pad_0x74[0x1d4];
    u8 timer_0x248[0xb8];
    base::global::CStrId id_0x300;
    f32 field_0x308;
    f32 field_0x30c;
    f32 field_0x310;
    s32 field_0x314;
    f32 shards;  // 0x318
    bool field_0x31c;
    u8 pad_0x31d[0x3];
    f32 field_0x320;
    bool field_0x324;
    u8 pad_0x325[0x3];
    base::global::CFilePathStrId id_0x328;
    bool field_0x330;
    u8 pad_0x331[0x3];
    f32 field_0x334;  // the grace period left
    f32 field_0x338;  // the hit flash left
    f32 field_0x33c;
    s32 field_0x340;
    s32 field_0x344;
    bool flag_0x348;
    bool field_0x349;
    u8 pad_0x34a[0x6];
    u8 message_0x350[0x100];
    bool field_0x450;
    u8 pad_0x451[0x7];
    UnkPlayerLifeOwner_ovb0049* owner;  // 0x458
    f32 field_0x460;
    u8 pad_0x464[0x4];
    u8 timer_0x468[0xb0];
    bool field_0x518;
    bool field_0x519;
    bool field_0x51a;

    UnkActor* Actor() { return reinterpret_cast<UnkActor*>(actor); }

    void vf_0x168(bool flag, f32 value) {
        reinterpret_cast<void (*)(UnkPlayerLife_ovb0049*, bool, f32)>(
            reinterpret_cast<void**>(vtable)[0x168 / 8])(this, flag, value);
    }
    void vf_0x170(f32 value) {
        reinterpret_cast<void (*)(UnkPlayerLife_ovb0049*, f32)>(reinterpret_cast<void**>(vtable)[0x170 / 8])(
            this, value);
    }
    void vf_0x1d0(s32 kind, UnkLifeMessage_ovb0049* message) {
        reinterpret_cast<void (*)(UnkPlayerLife_ovb0049*, s32, UnkLifeMessage_ovb0049*)>(
            reinterpret_cast<void**>(vtable)[0x1d0 / 8])(this, kind, message);
    }
};
static_assert(__builtin_offsetof(UnkPlayerLifeActor_ovb0049, inventory) == 0x270, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, id_0x328) == 0x328, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, message_0x350) == 0x350, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, owner) == 0x458, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, field_0x51a) == 0x51a, "layout");

// Counts down the hit flash and the grace period (the low-life timeline ids with them).
void fn_7101164f0c(UnkPlayerLife_ovb0049* self, f32 dt);
