#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkBlock_7100f8dca0.h"
#include "types.h"

// CEnvironmentSoundData (0x78 bytes), as its copy assignment (fn_7100f8e688) and move assignment (fn_7100f8e8f8) take
// it. SSound is a view of CEnvironmentSoundData::SSound: UnkSSound_7100f91ec0 (game/UnkSSound_7100f91ec0.h) for the
// copy, UnkSSound_7100f91fe4 (game/UnkSSound_7100f91fe4.h) for the move.
template <class SSound>
struct UnkEnvironmentSoundData_7100f8e688 {
    base::global::CStrId field_0x0;
    base::global::CFilePathStrId field_0x8;
    base::global::CStrId field_0x10;
    UnkBlock_7100f8dca0 field_0x18;
    base::global::CRntDictionary<base::global::CStrId, SSound> dictionary;  // 0x30
};
