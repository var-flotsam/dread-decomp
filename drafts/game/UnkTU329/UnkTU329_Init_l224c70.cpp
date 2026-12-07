// UnkTU329: static initialiser, the unit header ids and two sub-allocators.
// Names and layouts are placeholders.
#include <new>

#include "base/UnkAtExit.h"
#include "base/UnkDefaultAllocator.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::UnkSubAllocator;
using base::global::CStrId;

void DestroySubAllocator(void* self) asm("fn_7100081328");

struct UnkTU329Globals {
    u32 field_0x0;
    u32 field_0x4;
    CStrId binaries;
    CStrId sources;
    char pad_0x18[0x20];
    UnkSubAllocator first;
    UnkSubAllocator second;
};
extern UnkTU329Globals g_unk_7172699f08 __attribute__((visibility("hidden")));

void fn_7100224c70() {
    g_unk_7172699f08.field_0x4 = 6;
    new (&g_unk_7172699f08.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172699f08.binaries, g_unk_7101a19000);
    new (&g_unk_7172699f08.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172699f08.sources, g_unk_7101a19000);
    new (&g_unk_7172699f08.first) UnkSubAllocator();
    fn_7100000250(DestroySubAllocator, &g_unk_7172699f08.first, g_unk_7101a19000);
    new (&g_unk_7172699f08.second) UnkSubAllocator();
    fn_7100000250(DestroySubAllocator, &g_unk_7172699f08.second, g_unk_7101a19000);
}
