#pragma once

// UnkAtkLoader: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkItemRefs.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkLoader {
    virtual void vf_0x0() = 0;
    virtual void vf_0x8() = 0;
    virtual void Register(u32 file_id, void* data) = 0;  // 0x10
    virtual void vf_0x18() = 0;
    virtual void* Find(u32 file_id) = 0;  // 0x20
    UnkAtkArchive* archive;  // 0x8
};
