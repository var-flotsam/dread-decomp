// Pool component units (tools/tu_map.py: CCharClassLavaPoolComponent, and its copy in
// CCharClassWaterPoolComponent): the qualified id of the unit's blackboard property, built on first
// use (game/UnkGameBlackboard.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharClassLavaPoolComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

static inline const CGameBBPropID& GetQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (__builtin_expect(qid.id.data == &g_string_pool->empty, 0))
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

const CGameBBPropID& CLavaPoolComponent_GetLavaVolumesId() { return GetQualifiedId(g_unk_7172733360); }

const CGameBBPropID& CWaterPoolComponent_GetWaterVolumesId() { return GetQualifiedId(g_unk_7172734660); }
