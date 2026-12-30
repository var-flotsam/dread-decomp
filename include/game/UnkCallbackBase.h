#pragma once

// What every callback-set class shares: the refcounted owner a set holds, and the base of a set (a vtable, an
// owned type-erased array (a link's property path) and a count; 0x38 bytes). The set classes derive from it:
// UnkCallbackSet_7101a20950 (game/UnkCallbackSet_7101a20950.h), UnkCallbackSet_7101a33fa0
// (game/UnkCallbackSet_7101a33fa0.h), UnkLink_7101cb2880 (game/UnkLink_7101cb2880.h), UnkMovedCallbackSet
// (game/UnkMovedCallbackEntry.h) and the classes that the files using them still define for themselves
// (UnkCallbackSet_7101a20950_011141e8 in src/game_s7/fn_71011141e8.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/ErasedValueVector.h"

struct UnkRefCounted {
    virtual void vf0();
    virtual void vf8();
    virtual void Delete();
    s32 ref_count;
};

struct UnkCallbackBase {  // vtable g_unk_7101a20998
    virtual void vf0();
    OwnedErasedValueVector path;
    u32 field_0x30;

    UnkCallbackBase() : field_0x30(0) {}
};
