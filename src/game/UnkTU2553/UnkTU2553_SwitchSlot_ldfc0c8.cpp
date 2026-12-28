// Unit 2553 (CGameManager::CTunableGameManager): switches the game manager from blackboard slot `slot` to slot
// `mode`, unless (without `c`) the slot's stored name is already `a`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

bool fn_7101046e78(CBlackboard* self, CBlackboard* other, bool a, bool b);

// A blackboard and the rest of its 0x148-byte slot.
struct UnkBlackboardSlot_ldfc0c8 {
    CBlackboard blackboard;
    u8 pad_after[0x148 - sizeof(CBlackboard)];
};
static_assert(sizeof(UnkBlackboardSlot_ldfc0c8) == 0x148, "layout");

struct UnkGameManagerSlots_ldfc0c8 {
    u8 pad_0x0[0x608];
    void* field_0x608;
    u8 pad_0x610[0x968 - 0x610];
    UnkBlackboardSlot_ldfc0c8 slots[4];

    CBlackboard* Blackboard(u32 slot) { return &slots[slot].blackboard; }
};
static_assert(__builtin_offsetof(UnkGameManagerSlots_ldfc0c8, slots) == 0x968, "layout");

static inline const CGameBBPropID& DefId_ldfc0c8(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    return qid;
}

// Whether the name stored in the blackboard section is missing or differs from `name`.
static inline bool NameDiffers_ldfc0c8(CBlackboard* blackboard, const CRntString* name) {
    CStrId section = GameManagerIdTable().field_0x1bd0;
    UnkTunableLine stored(g_empty_text);
    const CGameBBPropID& id = DefId_ldfc0c8(g_unk_7172759a90);
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395c38(s, &id.id, stored.Str());
    if (!stored.IsEmpty() && name->data && name->data[0])
        return CRntString_KeysDiffer(stored.Str(), name);
    return true;
}

bool fn_7100dfc0c8(UnkGameManager* manager, const base::UnkNamedEntry* a, const base::UnkNamedEntry* b, bool c,
                   bool d, bool e, bool f, u32 slot, s32 mode) {
    auto* self = reinterpret_cast<UnkGameManagerSlots_ldfc0c8*>(manager);
    if (!self->field_0x608)
        return true;
    CBlackboard* blackboard = self->Blackboard(slot);
    if (!c && !NameDiffers_ldfc0c8(blackboard, reinterpret_cast<const CRntString*>(a)))
        return false;
    if (e)
        fn_7100dfc638(manager, blackboard, reinterpret_cast<const CRntString*>(a),
                      reinterpret_cast<const CRntString*>(b));
    if (slot != mode) {
        const bool last = mode == 3;
        const bool keep = !d;
        fn_7101046e78(self->Blackboard(mode), blackboard, keep, last);
    }
    if (f)
        fn_7101047178(blackboard);
    return true;
}
