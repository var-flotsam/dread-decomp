#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkValueEventBase.h"
#include "game/UnkVtableRecord_0x28.h"
#include "types.h"

// Eight pointers after the base (0x70 bytes).
struct UnkPointerArray_7101a86130 : UnkValueEventBase {
    void* pointers[8];

    void Destroy(void** vt) {
        for (int i = 7; i >= 0; --i)
            pointers[i] = nullptr;
        DestroyBase(vt);
    }
};

// The object with the vtable g_unk_7101a86030.
struct UnkObject_7101a86030 : UnkValueEventBase {
    UnkVtableRecord_0x28 field_0x30;
    u8 pad_0x58[0x88];
    UnkVtableRecord_0x28 field_0xe0;
    u8 pad_0x108[0x88];
    UnkPointerArray_7101a86130 field_0x190;
    UnkPointerArray_7101a86130 field_0x200;
    UnkPointerArray_7101a86130 field_0x270;
    UnkPointerArray_7101a86130 field_0x2e0;
    UnkPointerArray_7101a86130 field_0x350;
};
static_assert(sizeof(UnkObject_7101a86030) == 0x3c0, "UnkObject_7101a86030 layout");
