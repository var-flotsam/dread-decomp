// The destructor of fn_7100e4a1d0 (src/game_aca57c/fn_7100e4fd1c.cpp) for a 0x38-byte record without
// the leading words: two string ids and an array of string ids (base::global::CRntVector's layout):
// fn_7100004a44.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResType.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkIdVector.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkIdsRecord38 {
    UnkStrIdTwoStep id_0x0;
    UnkStrIdTwoStep id_0x8;
    UnkIdVector ids;

    __attribute__((always_inline)) ~UnkIdsRecord38() {}
};
static_assert(sizeof(UnkIdsRecord38) == 0x38, "UnkIdsRecord38 layout");

void fn_7100004a44(UnkResFormat* self) { reinterpret_cast<UnkIdsRecord38*>(self)->~UnkIdsRecord38(); }

