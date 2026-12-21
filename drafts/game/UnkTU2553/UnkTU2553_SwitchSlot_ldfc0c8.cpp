// Unit 2553 (CGameManager::CTunableGameManager): switches the game manager to the blackboard slot `mode` for the
// scenario `a`: unless `c` is set it first checks the slot's stored name differs from `a`, then loads the
// name, merges the blackboards and refreshes. Names and layouts are placeholders.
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

void fn_7101046e78(CBlackboard* self, CBlackboard* other, bool a, bool b);

// A blackboard and the rest of its 0x148-byte slot.
struct UnkBlackboardSlot_ldfc0c8 {
    CBlackboard blackboard;
    u8 pad_0xf0[0x58];
};
static_assert(sizeof(UnkBlackboardSlot_ldfc0c8) == 0x148, "layout");

struct UnkGameManagerSlots_ldfc0c8 {
    u8 pad_0x0[0x608];
    void* field_0x608;
    u8 pad_0x610[0x968 - 0x610];
    UnkBlackboardSlot_ldfc0c8 slots[4];
};
static_assert(__builtin_offsetof(UnkGameManagerSlots_ldfc0c8, slots) == 0x968, "layout");

bool fn_7100dfc0c8(UnkGameManager* manager, const base::UnkNamedEntry* a, const base::UnkNamedEntry* b, bool c,
                   bool d, bool e, bool f, u32 g, s32 mode) {
    auto* self = reinterpret_cast<UnkGameManagerSlots_ldfc0c8*>(manager);
    if (!self->field_0x608)
        return true;
    CBlackboard* blackboard = &self->slots[g].blackboard;
    if (!c) {
        CStrId section = GameManagerIdTable().field_0x1bd0;
        bool differs;
        {
            UnkTunableLine stored(g_empty_text);
            CGameBBPropID& qid = ItemQualifiedId(g_unk_7172759a90);
            if (qid.id.data == &g_string_pool->empty)
                fn_7100ae9a10(&qid, ItemSource(g_unk_7172759a90), base::global::CStrId::Empty());
            if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                fn_7100395c38(s, &qid.id, stored.Str());
            const CRntString* name = reinterpret_cast<const CRntString*>(a);
            if (!stored.IsEmpty() && name->data && name->data[0])
                differs = CRntString_KeysDiffer(stored.Str(), name);
            else
                differs = true;
        }
        if (!differs)
            return false;
    }
    if (e)
        fn_7100dfc638(manager, blackboard, reinterpret_cast<const CRntString*>(a),
                      reinterpret_cast<const CRntString*>(b));
    if (g != mode)
        fn_7101046e78(&self->slots[static_cast<u32>(mode)].blackboard, blackboard, !d, mode == 3);
    if (f)
        fn_7101047178(blackboard);
    return true;
}
