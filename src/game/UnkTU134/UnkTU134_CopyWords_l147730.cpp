// Unit 134 (tools/tu_map.py): a method of the object's second part (at +0x20 of the object): copies the
// object's block of 23 words out, unless `out` is that very block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSecondPart_l147730 {
    u8 pad_0x0[0x20];
};

struct UnkBlock_l147730 {
    u32 words[23];
};

struct UnkBlockOwner_l147730 {
    u8 pad_0x0[0x20];
    UnkSecondPart_l147730 second;  // 0x20
    UnkBlock_l147730 block;        // 0x40

    // The object a second part belongs to, its address formed as an integer: the original computes it
    // and reads the block from it, where a cast between bases folds into the reads' offsets.
    static const UnkBlockOwner_l147730* Of(const UnkSecondPart_l147730* second) {
        return reinterpret_cast<const UnkBlockOwner_l147730*>(reinterpret_cast<u64>(second) -
                                                              __builtin_offsetof(UnkBlockOwner_l147730, second));
    }

    void GetBlock(UnkBlock_l147730* out) const {
        if (&block != out) {
            for (u32 i = 0; i < 23; ++i)
                out->words[i] = block.words[i];
        }
    }
};
static_assert(__builtin_offsetof(UnkBlockOwner_l147730, block) == 0x40, "layout");

bool fn_7100147730(const UnkSecondPart_l147730* self, UnkBlock_l147730* out) {
    UnkBlockOwner_l147730::Of(self)->GetBlock(out);
    return true;
}
