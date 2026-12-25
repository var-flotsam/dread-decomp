// Unit 71 of tools/tu_map.py: the value of one base64 character, from a lazily built table indexed by
// character.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU71.h"
#include "types.h"

using base::global::CRntVector;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function's static table and its guard, as the compiler placed them.
struct UnkDecodeStatics_l0943c0 {
    u64 guard;
    CRntVector<u8> table;  // 0x8
};
__attribute__((visibility("hidden"))) extern UnkDecodeStatics_l0943c0 g_unk_7101d5a1a8;

static inline CRntVector<u8>& DecodeTable() {
    UnkDecodeStatics_l0943c0& s = g_unk_7101d5a1a8;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&s.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&s.guard)) {
            new (&s.table) CRntVector<u8>(0xf);
            fn_7100000250(fn_7100094798, &s.table, g_unk_7101a19000);
            __cxa_guard_release(&s.guard);
        }
    }
    return s.table;
}

// The 6-bit value of base64 character `c`; 0 for the padding '='.
u8 fn_71000943c0(u8 c) {
    CRntVector<u8>& table = DecodeTable();
    if (table.count == 0) {
        const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        table.Reserve(256);
        for (u64 i = 0; i < 64; ++i)
            table.GrowAt(static_cast<u8>(alphabet[i])) = i;
    }
    if (c == '=')
        return 0;
    return table.GrowAt(c);
}
