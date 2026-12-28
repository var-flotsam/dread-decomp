// CGoliathAIComponent's unit (tools/tu_map.py unit 844): whether the owner's collision container (+0x2a0)
// maps `object` to a non-empty id whose text contains the text of the unit's id at 0x71726e6740.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "game/CGoliathAIComponent.h"
#include "game/UnkGoliathIdData_b55.h"
#include "types.h"

using base::global::CStrId;

struct UnkCollisionContainer;

struct UnkGoliathOwner_l591c50 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkGoliathAI_l591c50 {
    u8 pad_0x0[0x30];
    UnkGoliathOwner_l591c50* owner;  // 0x30
};

// The text of the unit's id, counting the read.
static inline const char* PartText() {
    UnkGoliathIdData_b55* part = g_unk_71726e6740;
    ++part->count;
    return part->text ? part->text : g_empty_text;
}

// Whether an id names a part: not empty, and holding the unit's text.
static inline bool IsPartName(const CStrId& id) {
    const base::global::CRntString& name = id.data->String();
    ++id.data->reads;  // the read is counted even for the empty id
    if (id.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name, PartText());
}

bool fn_7100591c50(UnkGoliathAI_l591c50* self, void* object) {
    UnkCollisionContainer* collision = self->owner->collision;
    bool result = false;
    if (object && collision) {
        CStrId id(*fn_7100864018(collision, object));
        if (IsPartName(id))
            result = true;
    }
    return result;
}
