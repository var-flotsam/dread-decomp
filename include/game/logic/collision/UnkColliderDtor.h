#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPtrListNode.h"
#include "game/logic/collision/UnkColliderShape_b46a3.h"
#include "types.h"

struct UnkColliderDtor {
    void** vtable;
    u8 pad_0x8[0x128 - 0x8];
    void** list_vtable;           // 0x128
    u32 count;                    // 0x130
    UnkPtrListNode* head;         // 0x138
    UnkPtrListNode* tail;         // 0x140
    base::IAllocator* allocator;  // 0x148
    u8 pad_0x150[0x8];
    UnkColliderShape_b46a3* field_0x158;
    bool field_0x160;
    u32 field_0x164;

    void vf_0x38() { reinterpret_cast<void (*)(UnkColliderDtor*)>(vtable[7])(this); }
};
static_assert(__builtin_offsetof(UnkColliderDtor, field_0x164) == 0x164, "UnkColliderDtor layout");
