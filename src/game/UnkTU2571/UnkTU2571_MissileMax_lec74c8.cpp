// Unit 2571: a missile count from the game manager's blackboards: two per missile tank and ten per
// missile plus tank collected, ten more once the archive flag g_unk_717275b148 is set, plus 30 on
// difficulty 3 and 15 otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU500.h"
#include "types.h"

using base::global::CStrId;


static inline const CGameBBPropID& DefId_lec74c8(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    return qid;
}

// Reads the number `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadNumber_lec74c8(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                      f32* out) {
    const CGameBBPropID& name = DefId_lec74c8(def);
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &name.id, out);
}

// Reads the flag `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFlag_lec74c8(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                    bool* out) {
    const CGameBBPropID& name = DefId_lec74c8(def);
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &name.id, out);
}

u32 fn_7100ec74c8(u8* self) {
    CBlackboard* game = &g_unk_7101d47310->field_0x968;
    f32 tanks = 0.0f;
    ReadNumber_lec74c8(game, GameManagerIdTable().field_0x1bd8, g_unk_717275a358, &tanks);
    f32 plus_tanks = 0.0f;
    ReadNumber_lec74c8(game, GameManagerIdTable().field_0x1bd8, g_unk_717275a398, &plus_tanks);
    f32 total = tanks * 2.0f + plus_tanks * 10.0f;
    CBlackboard* archive = &g_unk_7101d47310->field_0x820;
    u32 count = total;

    bool upgraded = false;
    ReadFlag_lec74c8(archive, GameManagerIdTable().field_0x5a0, g_unk_717275b148, &upgraded);
    if (upgraded)
        count += 10;
    return (fn_7100dffc58(g_unk_7101d47310) == 3 ? 30 : 15) + count;
}
