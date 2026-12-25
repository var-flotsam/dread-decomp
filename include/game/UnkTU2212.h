#pragma once

// UnkTU2212: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2212,
// 0x7100c9c184-0x7100c9da0c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkStaticInitIds.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// A function-local static path and its guard.
struct UnkStaticPath2212 {
    base::global::FilePathStrIdBase path;
    u64 guard;

    void Init(const char* text) {
        if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&guard), __ATOMIC_ACQUIRE) & 1), 0)) {
            if (__cxa_guard_acquire(&guard)) {
                new (static_cast<void*>(&path)) base::global::CFilePathStrId(text, true);
                fn_7100000250(CFilePathStrId_Destroy, &path, g_unk_7101a19000);
                __cxa_guard_release(&guard);
            }
        }
    }
};

// The unit's statics: its header ids, the four sound paths of fn_7100c9eb08, then the effects' and models' paths, by
// tile type or by state.
struct UnkStatics_7100c9d380 {
    unk_static_init::HeaderIds ids;
    UnkStaticPath2212 kaerb[4];  // 0x18: "generic/kaerb_elit_01.wav" to 04
    f32 field_0x58;
    f32 field_0x5c;
    bool field_0x60;
    base::global::FilePathStrIdBase fx_default[3];         // 0x68
    base::global::FilePathStrIdBase powerbeam_destroy[3];  // 0x80
    base::global::FilePathStrIdBase fx_baby[3];            // 0x98
    base::global::FilePathStrIdBase fx_weight[3];          // 0xb0
    u8 presets[3][0x10];                                   // 0xc8
    base::global::FilePathStrIdBase models_respawn[10];    // 0xf8
    base::global::FilePathStrIdBase fx_respawn[10];        // 0x148
};
extern UnkStatics_7100c9d380 g_unk_7172795e88 __attribute__((visibility("hidden")));
