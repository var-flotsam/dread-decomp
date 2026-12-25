// Unit 99 (CTunableSoundSystemATK): records the source's size plus one in the current section,
// growing the section list to reach it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

struct UnkSource;

struct UnkSection_l0f4c10 {
    u32 field_0x00 = 0;
    u32 field_0x04 = 0;
    u32 field_0x08 = 0;
    u32 field_0x0c = 0;
    u32 field_0x10 = 0;
    u32 field_0x14 = 0;
    s32 size = 0;
    u32 field_0x1c = 0;
};

struct UnkSectionList {
    u32 count;
    u8 storage[8 * sizeof(UnkSection_l0f4c10)];

    s32 current;

    void SetCurrentSize(s32 size) { GrowAt(current).size = size; }

    UnkSection_l0f4c10* items() { return reinterpret_cast<UnkSection_l0f4c10*>(storage); }

    UnkSection_l0f4c10& GrowAt(u32 index) {
        if (index + 1 > count) {
            for (u64 i = count; i < index + 1; ++i)
                new (&items()[i]) UnkSection_l0f4c10();
            count = index + 1;
        }
        return items()[index];
    }
};

struct UnkTunable_l0f4c10 {
    u8 pad_0x00[0x28];
    UnkSource** source;
    u8 pad_0x30[0x08];
    UnkSectionList sections;
};

struct UnkAtkStreamSound;
s64 fn_710121e6b4(UnkAtkStreamSound* self);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71000f4c10(UnkTunable_l0f4c10* self) {
    UnkSource* source = *self->source;
    if (!source || self->sections.current < 0)
        return;
    const s32 size = fn_710121e6b4(reinterpret_cast<UnkAtkStreamSound*>(source)) + 1;
    self->sections.SetCurrentSize(size);
}
