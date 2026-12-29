// CAIManager's unit: whether any entry of the inline list at +0x8 (a u32 count followed directly by
// the pointers, at +0xc) leads to an object (entry +0x10, then +0x30) whose flag at +0x1b4 is set and
// that either has its +0x1b0 flag clear or a pointer at +0x1a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEmmyRegistry_b55.h"
#include "types.h"

struct UnkAIManagerTarget_A5_b69 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
};
struct UnkAIManagerLink_A5_b69 {
    u8 pad_0x0[0x30];
    UnkAIManagerTarget_A5_b69* target;
};
struct UnkAIManagerEntry_A5_b69 {
    u8 pad_0x0[0x10];
    UnkAIManagerLink_A5_b69* link;
};

struct UnkAIManagerList_A5_b69;

bool fn_7100dae840(UnkAIManagerList_A5_b69* self) {
    UnkEmmyList_b55& list = reinterpret_cast<UnkEmmyRegistry_b55*>(self)->field_0x8;
    u64 bytes = (u64)list.count * sizeof(void*);
    // the byte size, not the count, is tested for zero
    asm("" : "+r"(bytes));
    for (UnkAIManagerEntry_A5_b69 **it = reinterpret_cast<UnkAIManagerEntry_A5_b69**>(list.storage),
         **end = (UnkAIManagerEntry_A5_b69**)((char*)it + bytes); it != end; ++it) {
        UnkAIManagerTarget_A5_b69* target = (*it)->link->target;
        if (target && target->field_0x1b4 && (!target->field_0x1b0 || target->field_0x1a8))
            return true;
    }
    return false;
}
