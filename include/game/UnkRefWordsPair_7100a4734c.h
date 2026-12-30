#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkRefPtr.h"
#include "types.h"

// Three words, copied one by one.
struct UnkWords_7100a4734c {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkWords_7100a4734c(const UnkWords_7100a4734c& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8) {}
};

// A counted reference and the three words after it. UnkBaseTriggerWeakRecord (game/UnkBaseTriggerWeakRecord.h) is
// another view, with its copy-assignment and without this constructor.
struct UnkRefWordsPair_7100a4734c {
    UnkRefPtr ref;
    UnkWords_7100a4734c words;  // 0x8

    // The words come by value: they are read before the reference is taken.
    UnkRefWordsPair_7100a4734c(const UnkRefPtr& r, UnkWords_7100a4734c w) : ref(r), words(w) {}
};
static_assert(sizeof(UnkRefWordsPair_7100a4734c) == 0x18, "UnkRefWordsPair_7100a4734c layout");

// A counted reference to `object`.
inline UnkRefPtr RefTo_7100a4734c(UnkRefObject* object) {
    UnkRefPtr ref;
    ref.ptr = object;
    if (ref.ptr)
        ++ref.ptr->ref_count;
    return ref;
}
