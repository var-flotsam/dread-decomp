#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathRecord_b48.h"
#include "game/UnkTU32.h"

// A base::core::CAssetLink (0x18 bytes), built by fn_7100027464 and destroyed by fn_7100026f70.
struct UnkAssetLink_7100027464 {
    UnkStrIdPathRecord_b48 field_0x0;

    UnkAssetLink_7100027464(const UnkStrIdPathRecord_b48* src) { fn_7100027464(&field_0x0, src); }
    ~UnkAssetLink_7100027464() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(this)); }
};
