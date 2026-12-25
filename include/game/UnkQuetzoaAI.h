#pragma once

// The Quetzoa AI component (CQuetzoaAIComponent; unit 973 of tools/tu_map.py) as its constructor
// (fn_7100649b44) sets it up: 0x14b20 bytes, the boss AI base (fn_71003ac064) up to 0x149a0 and the
// component's own members after it. CQuetzoaXAIComponent's layout derives from it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU341.h"
#include "types.h"

// A callback set's base: an empty array and a count.
struct UnkCallbackBase_l649b44 {
    void** vtable;
    base::global::CRntVector<void*> field_0x8;
    u32 field_0x30;
    UnkCallbackBase_l649b44() : vtable(&g_unk_7101a20998[2]), field_0x8(0xf), field_0x30(0) {}
};

// A callback set.
struct UnkCallbackElem_l649b44 : UnkCallbackBase_l649b44 {
    void* field_0x38;
    u32 field_0x40;
    UnkCallbackElem_l649b44() {
        vtable = &g_unk_7101a20950[2];
        field_0x38 = nullptr;
        field_0x40 = 0;
    }
};

struct UnkListener_l649b44 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
};

struct UnkQuetzoaAI_l649b44 {
    void** vtable;
    u8 pad_0x8[0x14998];
    char field_0x149a0[0x40];
    char field_0x149e0[0x40];
    u64 field_0x14a20;
    u64 field_0x14a28;
    UnkCallbackElem_l649b44 field_0x14a30;
    UnkCallbackElem_l649b44 field_0x14a78;
    u64 field_0x14ac0[4];
    u64 field_0x14ae0;
    u8 field_0x14ae8;
    u8 pad_0x14ae9[0xb];
    u32 field_0x14af4;
    u32 field_0x14af8;
    u32 field_0x14afc;
    UnkListener_l649b44 field_0x14b00;
};
static_assert(sizeof(UnkQuetzoaAI_l649b44) == 0x14b20, "UnkQuetzoaAI_l649b44 layout");
