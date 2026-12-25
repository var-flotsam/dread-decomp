// Unit 2553 (CGameManager::CTunableGameManager): reads the cooldown flags from the game manager's blackboard
// and hands each one to the callback set that watches it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/UnkCooldownManager_ldf2b68.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

static_assert(__builtin_offsetof(UnkCooldownManager_ldf2b68, cooldown_watchers) == 0x1e28, "layout");
static_assert(__builtin_offsetof(UnkCooldownManager_ldf2b68, cooldown) == 0x2441, "layout");

// Reads the flag `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFlag_ldf2b68(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                    bool* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &qid.id, out);
}

void fn_7100df2b68(void* manager) {
    auto* self = static_cast<UnkCooldownManager_ldf2b68*>(manager);
    self->cooldown = false;
    bool finished = false;
    CBlackboard* blackboard = &self->blackboard;
    ReadFlag_ldf2b68(blackboard, GameManagerIdTable().field_0x1148,
                     g_unk_7172759278, &finished);
    if (!finished) {
        ReadFlag_ldf2b68(blackboard, GameManagerIdTable().field_0x1148,
                         g_unk_7172759238, &self->cooldown);
        fn_71000303c0(&self->cooldown_watchers, &self->cooldown);
    }
    self->field_0x2442 = false;
    ReadFlag_ldf2b68(blackboard, GameManagerIdTable().field_0x1150,
                     g_unk_7172759178, &self->field_0x2442);
    fn_71000303c0(&self->field_0x1ea8, &self->field_0x2442);
}
