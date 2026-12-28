// Unit 2644 (sound::CMusicVolumeOverride tunable): constructs the tunable in place: zeroed, the base
// tunable constructor, its vtable, every volume override set to -1 (unset), then the post-construction
// virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "game/UnkTUProperty.h"
#include "types.h"

extern void* g_unk_7101cac548[];

struct UnkTunableBase_l1a388 {
    void** vtable;
    u8 pad_0x8[0x1c];

    UnkTunableBase_l1a388() { fn_7100136ecc(reinterpret_cast<UnkTunable*>(this)); }
    void PostConstruct() { reinterpret_cast<void (*)(UnkTunableBase_l1a388*)>(vtable[3])(this); }
};

struct UnkMusicTable_l1a388 : UnkTunableBase_l1a388 {
    UnkMusicTable_l1a388() { vtable = g_unk_7101cac548 + 2; }
};

struct UnkMusicVolumeTunable_l1a388 : UnkMusicTable_l1a388 {
    f32 field_0x24 = -1.0f;
    f32 field_0x28 = -1.0f;
    f32 field_0x2c = -1.0f;
    f32 field_0x30 = -1.0f;
    f32 field_0x34 = -1.0f;
    f32 field_0x38 = -1.0f;
    f32 field_0x3c = -1.0f;
    f32 field_0x40 = -1.0f;
    f32 field_0x44 = -1.0f;
    f32 field_0x48 = -1.0f;
    f32 field_0x4c = -1.0f;
    f32 field_0x50 = -1.0f;
    f32 field_0x54 = -1.0f;
    f32 field_0x58 = -1.0f;
    f32 field_0x5c = -1.0f;
    f32 field_0x60 = -1.0f;
    f32 field_0x64 = -1.0f;
    f32 field_0x68 = -1.0f;
    f32 field_0x6c = -1.0f;
    f32 field_0x70 = -1.0f;
    f32 field_0x74 = -1.0f;
    f32 field_0x78 = -1.0f;
    f32 field_0x7c = -1.0f;
    f32 field_0x80 = -1.0f;
    f32 field_0x84 = -1.0f;
    f32 field_0x88 = -1.0f;
    f32 field_0x8c = -1.0f;
    f32 field_0x90 = -1.0f;
    f32 field_0x94 = -1.0f;
    f32 field_0x98 = -1.0f;
    f32 field_0x9c = -1.0f;
    f32 field_0xa0 = -1.0f;
    f32 field_0xa4 = -1.0f;
    f32 field_0xa8 = -1.0f;
    f32 field_0xac = -1.0f;
    f32 field_0xb0 = -1.0f;
    f32 field_0xb4 = -1.0f;
    f32 field_0xb8 = -1.0f;
    f32 field_0xbc = -1.0f;
    f32 field_0xc0 = -1.0f;
    f32 field_0xc4 = -1.0f;
    f32 field_0xc8 = -1.0f;
    f32 field_0xcc = -1.0f;
    f32 field_0xd0 = -1.0f;
    f32 field_0xd4 = -1.0f;
    f32 field_0xd8 = -1.0f;
    f32 field_0xdc = -1.0f;
    f32 field_0xe0 = -1.0f;
    f32 field_0xe4 = -1.0f;
    f32 field_0xe8 = -1.0f;
    f32 field_0xec = -1.0f;
    f32 field_0xf0 = -1.0f;
    f32 field_0xf4 = -1.0f;
    f32 field_0xf8 = -1.0f;
    f32 field_0xfc = -1.0f;
    f32 field_0x100 = -1.0f;
    f32 field_0x104 = -1.0f;
    f32 field_0x108 = -1.0f;
    f32 field_0x10c = -1.0f;
    f32 field_0x110 = -1.0f;
    f32 field_0x114 = -1.0f;
    f32 field_0x118 = -1.0f;
    f32 field_0x11c = -1.0f;
    f32 field_0x120 = -1.0f;
    f32 field_0x124 = -1.0f;
    f32 field_0x128 = -1.0f;
    f32 field_0x12c = -1.0f;
    f32 field_0x130 = -1.0f;
    f32 field_0x134 = -1.0f;
    f32 field_0x138 = -1.0f;
    f32 field_0x13c = -1.0f;
    f32 field_0x140 = -1.0f;
    f32 field_0x144 = -1.0f;
};
static_assert(sizeof(UnkMusicVolumeTunable_l1a388) == 0x148, "size");

void fn_710101a388(void* self) {
    memset(self, 0, sizeof(UnkMusicVolumeTunable_l1a388));
    (new (self) UnkMusicVolumeTunable_l1a388)->PostConstruct();
}
