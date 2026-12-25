// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2732.h"
#include "types.h"
#include "base/global/CRntVector.h"
#include "game/CInputComponent.h"

struct UnkPadRecorder_l19b75c;
void fn_710119b75c(UnkPadRecorder_l19b75c* self);

struct UnkList_710119b1cc {
    char* field_0x0;               // 0x0 (vtable)
    u32 field_0x8;                 // 0x8
    void* field_0x10;              // 0x10
    void* field_0x18;              // 0x18
    base::IAllocator* field_0x20;  // 0x20
    u32 field_0x28;                // 0x28

    explicit UnkList_710119b1cc(u32 flags)
        : field_0x0(g_unk_7101cb5328 + 0x10), field_0x8(0), field_0x10(nullptr), field_0x18(nullptr),
          field_0x20(GetDefaultAllocator()), field_0x28(flags) {}
};

struct Unk0_710119b1cc {
    u32 field_0x0;      // 0x0
    u32 field_0x4;      // 0x4
    u32 field_0x8;      // 0x8
    f32 field_0xc[32];  // 0xc
    u32 field_0x8c;     // 0x8c

    Unk0_710119b1cc() : field_0x0(0), field_0x4(0), field_0x8(0), field_0x8c(0xfe) {
        for (f32& value : field_0xc)
            value = 0.0f;
    }
};

struct UnkSingleton_710119b1cc {
    UnkList_710119b1cc field_0x0;        // 0x0
    Unk0_710119b1cc field_0x30[60];  // 0x30
    u32 field_0x21f0;                    // 0x21f0
    bool field_0x21f4;                   // 0x21f4
    f32 field_0x21f8;                    // 0x21f8
    f32 field_0x21fc;                    // 0x21fc
    bool field_0x2200;                   // 0x2200

    UnkSingleton_710119b1cc()
        : field_0x0(0x13), field_0x21f0(0), field_0x21f4(true), field_0x21f8(0.0f), field_0x21fc(60.0f),
          field_0x2200(false) {}
};

void fn_710119b1cc() {
    if (!g_unk_7172729910)
        g_unk_7172729910 = new (AllocateObject(0x2208, 0x3f)) UnkSingleton_710119b1cc();
    fn_710119b75c(static_cast<UnkPadRecorder_l19b75c*>(g_unk_7172729910));
}
