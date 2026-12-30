#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkResFactory;

// The statics at 0x716e5543a0 of msapi::res::CRenderRes's unit (tools/tu_map.py), laid out together by the compiler.
struct UnkStatics_716e5543a0 {
    base::global::CFilePathStrId field_0x0;
    base::global::CFilePathStrId field_0x8;
    UnkResPathVec paths;           // 0x10
    UnkResFactory* field_0x38[1];  // 0x38: used by address only
};
