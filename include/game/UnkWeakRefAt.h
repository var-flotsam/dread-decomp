// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "game_s2/WeakHandle.h"

// The same setter for weak references at other offsets, in other units.
template <u32 Offset>
struct UnkWeakRefAt {
    u8 pad_0x0[Offset];
    WeakHandle* ref;
};

// Makes the weak reference at offset 0 refer to another object's handle (game_aca57c/fn_7100d78378).
void SetWeakRefAt0ToObjectHandle(UnkWeakRefAt<0>* self, UnkWeakTarget* other);
void fn_71010e6038(UnkWeakRefAt<0xc30>* self, UnkWeakTarget* other);
