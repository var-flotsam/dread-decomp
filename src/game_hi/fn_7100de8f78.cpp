// Returns a new reference to a ref-counted handle's object and records the object once in a
// function-local static registry (a fixed array of handles behind a u32 count).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkStrIdRegistry.h"
#include "base/global/CStrId.h"
#include "game/UnkRefRegistry.h"
#include "types.h"

using base::global::CStrId;

#if defined(__aarch64__)
static UnkRefRegistry& GetRegistry_de8f78() {
    static UnkRefRegistry s;
    return s;
}
#else
// On the port the registry is the image's (0x71727bf4d8, its guard 0x71727bee30), which
// fn_7100de917c copies into the game manager's id table: a function-local static here would be the
// executable's own copy, and the manager would find no ids (fn_7100de9540 then indexed an empty table).
extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);
static UnkRefRegistry& GetRegistry_de8f78() {
    if (!(*reinterpret_cast<u8*>(&g_unk_71727bee30.guard) & 1) && __cxa_guard_acquire(&g_unk_71727bee30.guard)) {
        new (&g_unk_71727bee30.registry) UnkRefRegistry;
        __cxa_guard_release(&g_unk_71727bee30.guard);
    }
    return g_unk_71727bee30.registry;
}
#endif

CStrId fn_7100de8f78(const CStrId& src) {
    CStrId r(src);
    for (CStrId *it = GetRegistry_de8f78().begin(), *e = GetRegistry_de8f78().end(); it != e; ++it)
        if (it->data == r.data)
            return r;
    GetRegistry_de8f78().Add(r);
    return r;
}

// Not an original function: a stand-in for the other statics that the original TU's merged
// globals place between the registry's guard and the registry (0x6a8 bytes apart). Without it
// Clang's global merging puts them 8 bytes apart and the guarded init addresses differ.
static u64 s_layoutPadA_de8f78;
static u64 s_layoutPadB_de8f78[0x6a0 / 8];
u64 LayoutPad_de8f78(u32 i) { return s_layoutPadA_de8f78 += s_layoutPadB_de8f78[i]++; }
