// From unit 45 of tools/tu_map.py (0x710006b6a4-0x710006d2a0): the start-up of the 0x48-byte
// singleton g_unk_7101d47340 (src/base/global/UnkInputHolder.cpp has its constructor): its first
// word, the pad input object (0x998 bytes, allocated with flags 0x51 and cleared), is built over the base
// fn_710006daf0 with the vtable g_unk_7101a1a180 and then initialised through its vtable slot 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101a1a180[];

struct UnkPadInput_710006cdb8 {
    void** vtable;
    u8 unk_0x8[0x990];

    void vf_0x10() { reinterpret_cast<void (*)(UnkPadInput_710006cdb8*)>(vtable[2])(this); }
};

void fn_710006daf0(UnkPadInput_710006cdb8* self);

// The holder is left incomplete as in src/engine/UnkEngineStart.cpp; its first word is the pad input object.
struct UnkInputHolder;

void fn_710006cdb8(UnkInputHolder* holder) {
    auto* input = static_cast<UnkPadInput_710006cdb8*>(AllocateObject(0x998, 0x51));
    memset(input, 0, 0x998);
    fn_710006daf0(input);
    input->vtable = g_unk_7101a1a180 + 2;
    *reinterpret_cast<UnkPadInput_710006cdb8**>(holder) = input;
    if (input)
        input->vf_0x10();
}
