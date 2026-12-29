#pragma once

// A music request as its callers build it on the stack for the music manager (fn_7100fd54c4 of
// game/sound/CMusicManager/CTunableMusicManager.h): its settings, its list of file paths and its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCopyVec_b56.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

// A file path and three words (built by fn_7100456ac0). game/sound/UnkMusicPathVec.h has the same record with a
// point in place of the words.
struct UnkMusicPath_l08cdc0 {
    base::global::CFilePathStrId path;
    u32 field_0x8;
    s32 field_0xc;
    s32 field_0x10;
};
static_assert(sizeof(UnkMusicPath_l08cdc0) == 0x18, "UnkMusicPath_l08cdc0 layout");

template <>
inline void UnkCopyVec_b56<UnkMusicPath_l08cdc0>::Reserve(u32 n) {
    fn_7100456980(reinterpret_cast<UnkPathVec_b0019*>(this), n);
}

// The request's paths.
struct UnkMusicPathList_l08cdc0 : UnkCopyVec_b56<UnkMusicPath_l08cdc0> {
    UnkMusicPathList_l08cdc0() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~UnkMusicPathList_l08cdc0() { Free(); }

    // Appends a fresh path and returns it.
    UnkMusicPath_l08cdc0& Add() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&data[i]));
        count = n;
        UnkMusicPath_l08cdc0* end = &data[n];
        return n ? end[-1] : *end;
    }
};

struct UnkMusicRequest_l08cdc0 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    u32 field_0xc = 0;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u64 field_0x18 = 0;
    bool field_0x20 = false;
    bool field_0x21 = false;
    bool field_0x22 = false;
    bool field_0x23 = false;
    bool field_0x24 = false;
    bool field_0x25 = false;
    bool field_0x26 = true;
    UnkMusicPathList_l08cdc0 paths;  // 0x28
    u64 field_0x50 = 0;
    base::global::CStrId name{g_empty_text, true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_l08cdc0) == 0x60, "UnkMusicRequest_l08cdc0 layout");
