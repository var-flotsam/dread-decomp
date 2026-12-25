// CDropComponent's unit: the drop colours named in a text (split at "|"), or-ed together as bits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkNodeOwner.h"
#include "base/global/CRntString.h"
#include "types.h"

using base::global::CRntString;

// The string list's inlined constructor: nodes from the default allocator, allocation flags 0x13.
static inline void InitColorList(UnkStrList30* list) {
    list->field_0x8 = 0;
    list->field_0x10 = nullptr;
    list->field_0x18 = nullptr;
    list->field_0x20 = GetDefaultAllocator();
    *reinterpret_cast<u32*>(list->pad_0x28) = 0x13;
    list->vtable = g_unk_7101a1a4a8 + 2;
    list->field_0x30 = g_block_pool_vtable + 0x10;
    list->field_0x38 = nullptr;
    BlockFreeList_Construct(&list->field_0x40);
    *reinterpret_cast<u32*>(list->pad_0x68) = 0;
    list->field_0x6c = 0;
}

static inline s32 ColorBit(const CRntString* part) {
    if (CRntString_EqualsCString(part, "YELLOW"))
        return 1;
    if (CRntString_EqualsCString(part, "RED"))
        return 2;
    if (CRntString_EqualsCString(part, "GREEN"))
        return 4;
    if (CRntString_EqualsCString(part, "ORANGE"))
        return 8;
    return CRntString_EqualsCString(part, "ALL") ? -1 : 0;
}

// "YELLOW" is bit 0, "RED" bit 1, "GREEN" bit 2, "ORANGE" bit 3; "ALL" sets every bit.
s32 fn_71007c43b4(const char* text) {
    UnkStrList30 parts;
    InitColorList(&parts);
    fn_71000730a0(text, "|", &parts);
    s32 colors = 0;
    for (UnkListNode<0x30>* node = parts.field_0x10; node; node = node->next) {
        const CRntString* part = reinterpret_cast<const CRntString*>(node);
        if (CRntString_EqualsCString(part, "ALL"))
            colors = -1;
        else
            colors |= ColorBit(part);
    }
    fn_71000732d4(&parts);
    return colors;
}
