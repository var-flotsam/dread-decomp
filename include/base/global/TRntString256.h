#pragma once

// base::global::TRntString256, the name reflection gives it (src/reflection_types/, 0x148 bytes by its
// descriptor): a CRntString with room for 0x100 characters in place. Its constructor (fn_71000a01c8) builds the
// string on the allocator that follows it (CRntString_InitWithAllocator), whose virtual table is
// g_inline_string_256_allocator_vtable; game_aca57c/UnkBufferString.h builds the same strings on the stack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

namespace base::global {

class TRntString256 : public CRntString {
public:
    TRntString256();
    TRntString256(const TRntString256& other);
    ~TRntString256();

    // 0x30: the string's own allocator: its virtual table, the 0x100 bytes it hands out, a pointer to the end of
    // the last block handed out (0x138) and how many blocks are out (0x140), both zero to begin with.
    alignas(8) u8 inline_allocator[0x118];
};
static_assert(sizeof(TRntString256) == 0x148, "base::global::TRntString256 layout");

}  // namespace base::global
