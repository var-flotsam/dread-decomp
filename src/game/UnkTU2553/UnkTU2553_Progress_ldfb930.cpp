// Unit 2553 (CGameManager::CTunableGameManager): the game progress in percent: the progress count the
// blackboard holds over the maximum the script's Init.GetMaxGameProgressStats returns. Names and layouts
// are placeholders.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/PropertyBag.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;

// Calls the script function `name`, collecting what it returns in `results`.
bool CallScriptFunctionByName(PropertyBag* results, const char* name, const char* fmt, ...);

struct UnkIdHash_ldfb930 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_ldfb930(PropertyBag& results, const CStrId& id) {
    PropertyRecord* records = results.records.data;
    u64 key = reinterpret_cast<UnkIdHash_ldfb930*>(id.data)->hash;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[results.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

static inline const CGameBBPropID& DefId_ldfb930(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    return qid;
}

s32 fn_7100dfb930() {
    UnkGameManager* manager = g_unk_7101d47310;
    f32 ratio = 0.0f;
    PropertyBag results;
    if (CallScriptFunctionByName(&results, "Init.GetMaxGameProgressStats", g_empty_text)) {
        const CGameBBPropID& name = DefId_ldfb930(g_unk_71727590f8);
        s32 total = 0;
        PropertyRecord* it = FindRecord_ldfb930(results, name.id);
        if (it != &results.records.data[results.records.count] && it->kind == 'i') {
            CRntFile_Seek(&results.stream, it->position, 0);
            fn_710007c70c(&results.stream, &total, 4);
        }
        s32 progress = 0;
        if (total > 0) {
            CBlackboard* blackboard = &manager->field_0x968;
            const CStrId& section = GameManagerIdTable().field_0x1148;
            if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                fn_7100395a30(s, &name, &progress);
            if (total > 0)
                ratio = (f32)progress / (f32)total;
        }
    }
    return (s32)(ratio * 100.0f);
}
