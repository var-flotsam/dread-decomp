#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkIdMap_b0213.h"
#include "game/UnkTU2602.h"
#include "game/UnkTU2640.h"
#include "types.h"

// The 0x50-byte value a dictionary keeps, built, moved and destroyed out of line: a string id, then the rest of the
// map. UnkNamedMap_b0213 (game/UnkIdMap_b0213.h) is another view.
struct UnkIdMap_7100fee558 {
    base::global::StringPoolEntry* id;  // 0x0, a string id
    u8 pad_0x8[0x48];

    UnkIdMap_7100fee558() { fn_7100f89e44(reinterpret_cast<UnkNamedSlots_lf89e44*>(this)); }
    UnkIdMap_7100fee558(UnkIdMap_7100fee558&& other) {
        fn_7100fee558(reinterpret_cast<UnkNamedMap_b0213*>(this), reinterpret_cast<UnkNamedMap_b0213*>(&other));
    }
    ~UnkIdMap_7100fee558() { fn_7100fee034(this); }

    base::UnkStrIdMember& Id() { return reinterpret_cast<base::UnkStrIdMember&>(id); }
};
static_assert(sizeof(UnkIdMap_7100fee558) == 0x50, "layout");
