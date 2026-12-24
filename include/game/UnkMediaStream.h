// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkMediaStream {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::reflection::CType* vf_0x18();

    u8 pad_0x8[0x58];
    u8 field_0x60;  // a media::CMovieStreamNx's part, passed by address
};
