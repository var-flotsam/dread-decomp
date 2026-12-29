// Unit 2200 (hint CCutSceneDef): the move assignment of the record fn_7100c8c7b4 copy-assigns: its ids are
// taken over and its four arrays (takes, shots, path ids, path entries) take over the other's storage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/UnkTakenStrId.h"
#include "game/UnkCutsceneRecord_lc8c338.h"
#include "game/UnkSpitVec3_3f3e04.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkPathEntry_lc8cdf4 {
    CFilePathStrId path;
    u64 value;
};

struct UnkRecord_lc8cdf4 {
    u32 field_0x0;
    UnkTakenStrId field_0x8;
    CFilePathStrId field_0x10;
    UnkSpitVec3_3f3e04 field_0x18;
    UnkTakenStrId field_0x28;
    UnkTakenStrId field_0x30;
    UnkTakenStrId field_0x38;
    UnkTakenStrId field_0x40;
    UnkTakenStrId field_0x48;
    UnkTakenStrId field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    bool field_0x64;
    CRntVector<UnkTake_lc8c338> takes;  // 0x68
    CRntVector<UnkShot_lc8c338> shots;  // 0x90
    CRntVector<CFilePathStrId> paths;  // 0xb8
    CRntVector<UnkPathEntry_lc8cdf4> entries;  // 0xe0
    u32 field_0x108;

    UnkRecord_lc8cdf4& operator=(UnkRecord_lc8cdf4&& other) asm("fn_7100c8cdf4");  // fn_7100c8cdf4
};
static_assert(__builtin_offsetof(UnkRecord_lc8cdf4, takes) == 0x68, "takes");
static_assert(__builtin_offsetof(UnkRecord_lc8cdf4, field_0x108) == 0x108, "field_0x108");

UnkRecord_lc8cdf4& UnkRecord_lc8cdf4::operator=(UnkRecord_lc8cdf4&& other) = default;
