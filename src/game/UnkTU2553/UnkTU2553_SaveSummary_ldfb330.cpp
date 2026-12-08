// Unit 2553 (CGameManager::CTunableGameManager): the save slot's summary line: the localized text of
// "#GUI_MISC003", the play time as hh:mm:ss and the game progress in percent that the script's
// Scenario.GetGameProgressPctInTable returns. Names and layouts are placeholders.
#include <stdio.h>

#include <algorithm>

#include "../../game_aca57c/UnkBufferString.h"
#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU500.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// Calls the script function `name`, collecting what it returns in `results`.
bool CallScriptFunctionByName(PropertyBag* results, const char* name, const char* fmt, ...);

// The text the language gives (as src/game/CScenario.cpp declares it).
struct UnkDialogText : UnkGuiText {
    ~UnkDialogText() { fn_7100066e44(this); }
    const u32* Chars() const { return *reinterpret_cast<const u32* const*>(unk_0x0 + 8); }
};

struct UnkIdHash_ldfb330 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_ldfb330(PropertyBag& results, const CStrId& id) {
    PropertyRecord* records = results.records.data;
    u64 key = reinterpret_cast<UnkIdHash_ldfb330*>(id.data)->hash;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[results.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

static inline const CGameBBPropID& DefId_ldfb330(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    return qid;
}

// Reads the float `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFloat_ldfb330(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                     f32* out) {
    const CGameBBPropID& name = DefId_ldfb330(def);
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &name, out);
}

static inline UnkLanguage* Language_ldfb330() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

CRntString fn_7100dfb330(UnkGameManager* self) {
    f32 play_time = 0.0f;
    ReadFloat_ldfb330(&self->field_0x968, GameManagerIdTable().field_0x1148,
                      g_unk_7172758cf0, &play_time);

    f32 progress = 0.0f;
    PropertyBag results;
    if (CallScriptFunctionByName(&results, "Scenario.GetGameProgressPctInTable", g_empty_text)) {
        CStrId id("GameProgressPct", true);
        PropertyRecord* it = FindRecord_ldfb330(results, id);
        if (it != &results.records.data[results.records.count]) {
            switch (it->kind) {
            case 'f':
                CRntFile_Seek(&results.stream, it->position, 0);
                fn_710007c70c(&results.stream, &progress, 4);
                break;
            case 'i': {
                s32 value;
                CRntFile_Seek(&results.stream, it->position, 0);
                fn_710007c70c(&results.stream, &value, 4);
                progress = value;
                break;
            }
            }
        }
    }

    UnkBufferString<0x80, g_unk_7101a1b750> time;
    char buffer[0x200];
    u32 seconds = static_cast<s32>(play_time);
    u32 secs = seconds % 60;
    u32 hours = seconds / 3600;
    u32 minutes = seconds / 60 % 60;
    sprintf(buffer, "%02d:%02d:%02d", hours, minutes, secs);
    CRntString_AssignCString(time.Str(), buffer);
    {
        static CStrId s_label("#GUI_MISC003", true);
        UnkDialogText text = fn_710119d040(Language_ldfb330(), s_label);
        const u32* chars = text.Chars();
        sprintf(buffer, "%ls / %s / %3.0f%% ", chars ? chars : g_unk_7101648434,
                time.Str()->data ? time.Str()->data : g_empty_text, progress);
    }
    return CRntString(buffer);
}
