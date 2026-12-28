// UnkTU329: static initialiser, the unit header ids and two sub-allocators.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/UnkDefaultAllocator.h"
#include "base/global/CStrId.h"
#include "game/UnkTU329Statics.h"
#include "types.h"

using base::UnkSubAllocator;
using base::global::CStrId;

void fn_7100224c70() {
    g_unk_7172699f08.field_0x4 = 6;
    new (&g_unk_7172699f08.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172699f08.binaries, g_unk_7101a19000);
    new (&g_unk_7172699f08.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172699f08.sources, g_unk_7101a19000);
    new (&g_unk_7172699f08.allocator_a) UnkSubAllocator();
    fn_7100000250(UnkSubAllocator::Destructor(), &g_unk_7172699f08.allocator_a, g_unk_7101a19000);
    new (&g_unk_7172699f08.allocator_b) UnkSubAllocator();
    fn_7100000250(UnkSubAllocator::Destructor(), &g_unk_7172699f08.allocator_b, g_unk_7101a19000);
}
