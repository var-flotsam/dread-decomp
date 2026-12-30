#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkPoolListTag_deb914;
template <>
struct base::UnkPoolListTraits<UnkPoolListTag_deb914> {
    static char* vtable() { return g_unk_7101a20a30; }
    static char* base_vtable() { return g_unk_7101a20a50; }
};
using UnkPoolList_deb914 = base::UnkPoolList<UnkPoolListTag_deb914, 0x8, 0x10>;

namespace base {
template <> UnkPoolList<UnkPoolListTag_deb914, 0x8, 0x10>::UnkPoolList(u32 n, u32 unused, u32 flags, IAllocator* a);  // fn_7100de5f98
}  // namespace base
