// CEmmyAIComponent unit (tools/tu_map.py, the name from reflection): whether `part` is named
// "collision_head" (its string id at +0x20 against a function-local static id). Same shape as
// fn_71008ca968.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkEmmyCollisionPart {
    u8 unk_0x0[0x20];
    StringPoolEntry* name;  // 0x20
};

bool CEmmyAIComponent_IsCollisionHeadPart(void*, const UnkEmmyCollisionPart* part) {
    static CStrId s_head("collision_head", true);
    return part && part->name == s_head.data;
}
