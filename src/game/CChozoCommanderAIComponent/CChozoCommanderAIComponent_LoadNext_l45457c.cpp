// CChozoCommanderAIComponent's unit (665): hands the owner (+0x30) a delay of a tenth of a second and has the game
// manager load the scenario that the unit's three ids name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The unit's string ids, one object in the original (its static ids merged); the unit's initialiser sets them.
struct UnkCommanderIds_l45457c {
    CStrId field_0x0[8];
    CStrId load_names[3];  // 0x40: the names that the load takes
};
extern UnkCommanderIds_l45457c g_unk_71726c94e8 __attribute__((visibility("hidden")));

struct UnkCommanderAI_l45457c {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
};

// The id's whole string, counting the read.
static inline const CRntString& UseName(const CStrId& id) {
    base::global::StringPoolEntry* entry = id.data;
    ++entry->reads;
    return entry->String();
}

void fn_710045457c(UnkCommanderAI_l45457c* self) {
    fn_7100d7b054(self->owner, 0.1f);
    UnkGameManager* manager = g_unk_7101d47310;
    const CRntString& a = UseName(g_unk_71726c94e8.load_names[0]);
    const CRntString& b = UseName(g_unk_71726c94e8.load_names[1]);
    const CRntString& c = UseName(g_unk_71726c94e8.load_names[2]);
    fn_7100df28d0(manager, a, b, c, CStrId(g_empty_text, true), true, CRntString(g_empty_text), CStrId::Empty(), 0,
                  nullptr, 0.0f);
}
