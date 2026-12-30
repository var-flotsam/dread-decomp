#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkVec3.h"
#include "types.h"

// An inline element of a SNavMeshPath (0x120-byte polymorphic, slot 3 answers a position). It is packed to 4 bytes,
// as the elements start at +0xc of the path's base.
#pragma pack(push, 4)
struct UnkNavMeshPathElement_71002ae1b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const UnkVec3* vf_0x18();
    u8 pad_0x8[0x118];
};
#pragma pack(pop)
static_assert(sizeof(UnkNavMeshPathElement_71002ae1b0) == 0x120, "UnkNavMeshPathElement_71002ae1b0 layout");
