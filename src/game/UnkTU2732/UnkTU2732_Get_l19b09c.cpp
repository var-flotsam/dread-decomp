// UnkTU2732: creates the item list singleton on first use, then hands it to fn_710119b2fc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CInputComponent.h"
#include "game/UnkTU2732.h"
#include "types.h"

struct UnkItemList_l19b2fc;
void fn_710119b2fc(UnkItemList_l19b2fc* self);

namespace {

struct UnkHeader_l19b09c {
    char* vtable;                 // 0x0
    u32 field_0x8;                // 0x8
    void* field_0x10;             // 0x10
    void* field_0x18;             // 0x18
    base::IAllocator* allocator;  // 0x20
    u32 flags;                    // 0x28

    explicit UnkHeader_l19b09c(u32 flags)
        : vtable(g_unk_7101cb5328 + 0x10), field_0x8(0), field_0x10(nullptr), field_0x18(nullptr),
          allocator(GetDefaultAllocator()), flags(flags) {}
};

struct UnkEntry_l19b09c {
    u32 field_0x0;                 // 0x0
    u32 field_0x4;                 // 0x4
    u32 field_0x8;                 // 0x8
    f32 field_0xc[32];             // 0xc
    u32 field_0x8c;                // 0x8c

    UnkEntry_l19b09c() : field_0x0(0), field_0x4(0), field_0x8(0), field_0x8c(0xfe) {
        for (f32& value : field_0xc)
            value = 0.0f;
    }
};

struct UnkSingleton_l19b09c {
    UnkHeader_l19b09c header;       // 0x0
    UnkEntry_l19b09c entries[60];   // 0x30
    u32 field_0x21f0;               // 0x21f0
    bool field_0x21f4;              // 0x21f4
    f32 field_0x21f8;               // 0x21f8
    f32 field_0x21fc;               // 0x21fc
    bool field_0x2200;              // 0x2200

    UnkSingleton_l19b09c()
        : header(0x13), field_0x21f0(0), field_0x21f4(true), field_0x21f8(0.0f), field_0x21fc(60.0f),
          field_0x2200(false) {}
};
static_assert(sizeof(UnkSingleton_l19b09c) == 0x2208, "size");

}  // namespace

void fn_710119b09c() {
    if (!g_unk_7172729910)
        g_unk_7172729910 = new (AllocateObject(0x2208, 0x3f)) UnkSingleton_l19b09c();
    fn_710119b2fc(static_cast<UnkItemList_l19b2fc*>(g_unk_7172729910));
}
