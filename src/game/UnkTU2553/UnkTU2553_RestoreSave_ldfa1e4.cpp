// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): a load request that came through: when the
// loaded profile has its three properties, copies the reserve tanks' flags from the archive to the group table, closes
// the two GUI flag objects, hands the groups to the blackboard at +0xab0 and tells the script.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistry.h"
#include "base/animation/CAnimationResource.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CReserveTankInfo.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU500.h"
#include "game/UnkTU63.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkCounters_ec6c58;
void fn_7100dfe36c(UnkGameManager* manager);
void fn_7100ec6c58(UnkCounters_ec6c58* self, bool keep);
void fn_7100ec735c(u8* self);

// The load request: its result is zero when the load went well.
struct UnkRequestSource_dfa010;
struct UnkLoadRequest_dfa010 {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u8 pad_0x44[0x14];
    UnkRequestSource_dfa010* field_0x58;
};

// A definition's qualified id (game/UnkGameBlackboard.h), built on first use (as in fn_710092f204).
struct UnkDef_7100fc4b34 : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};

static inline const CGameBBPropID& DefId(UnkDef_7100fc4b34& def) {
    if (def.qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&def.qid, &def, CStrId::Empty());
    return def.qid;
}

static inline const CGameBBPropID& DefId(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), CStrId::Empty());
    return qid;
}

struct UnkSaveGuiRef {
    u8 pad_0x0[0x10];
    void* target;
};

// The members of the game manager this function uses that the shared layout leaves as padding.
struct UnkGameManagerSaveView {
    u8 pad_0x0[0x738];
    f32 field_0x738;
    u8 pad_0x73c[0xe4];
    CBlackboard archive;  // 0x820
    u8 pad_0x910[0x1a0];
    CBlackboard field_0xab0;
    u8 pad_0xba0[0x58];
    CBlackboard groups;  // 0xbf8
    u8 pad_0xce8[0x1570];
    UnkSaveGuiRef* popup;  // 0x2258
    u8 pad_0x2260[0x10];
    UnkSaveGuiRef* tutorial;  // 0x2270
};
static_assert(__builtin_offsetof(UnkGameManagerSaveView, archive) == 0x820, "layout");
static_assert(__builtin_offsetof(UnkGameManagerSaveView, groups) == 0xbf8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerSaveView, popup) == 0x2258, "layout");
static_assert(__builtin_offsetof(UnkGameManagerSaveView, tutorial) == 0x2270, "layout");

template <class T>
static inline T* Instance(T*& slot, u64 size, void (*construct)(T*)) {
    T* object = slot;
    if (!object) {
        object = static_cast<T*>(AllocateObject(size, 0x3f));
        construct(object);
        slot = object;
    }
    return object;
}

static inline UnkCounters_ec6c58* Counters() {
    return reinterpret_cast<UnkCounters_ec6c58*>(Instance(g_unk_71726bc558, 0x10, fn_7100ec65fc));
}

struct UnkMode_ldfa1e4 {
    void* vtable;
    CRntString name;  // 0x8
};

static inline bool IsMode(UnkGameManager* self, const char* name) {
    auto* mode = static_cast<const UnkMode_ldfa1e4*>(self->field_0x498);
    return mode && CRntString_EqualsCString(&mode->name, name);
}

// Reads the flag `name` of the section `section` into `out` (left as it is when the section is missing).
static inline void GetFlag(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &name.id, out);
}

static inline void GetFloat(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, f32* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &name, out);
}

// Sets the flag `name` of the group table's section `section` (created when there is none), unless the table is locked.
static inline void SetGroupFlag(UnkGameManagerSaveView* view, const CStrId& section, const CGameBBPropID& name,
                                bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(&view->groups, section)) {
        if (!view->groups.field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

void fn_7100dfa1e4(UnkGameManager* self, UnkLoadRequest_dfa010* request) {
    if (request->field_0x40 != 0) {
        fn_7100087dc8(Instance(g_unk_7101d4b5a0, 0x70, fn_7100087388), nullptr, 4);
        return;
    }
    UnkGameManagerSaveView* view = reinterpret_cast<UnkGameManagerSaveView*>(self);
    CBlackboard* groups = &view->groups;
    {
        CStrId section = GameManagerIdTable().field_0x1bd0;
        bool complete = fn_71010474f4(groups, section, DefId(g_unk_71727599d0).id);
        complete &= fn_71010474f4(groups, section, DefId(g_unk_7172759a10).id);
        complete &= fn_71010474f4(groups, section, DefId(g_unk_7172759a50).id);
        if (!complete)
            return;

        CBlackboard* archive = &view->archive;
        bool flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbc40), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbc40), &flag);
        flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbc80), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbc80), &flag);
        flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbcc0), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbcc0), &flag);
        flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbd00), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbd00), &flag);
        flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbd40), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbd40), &flag);
        flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbd80), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbd80), &flag);
        flag = false;
        GetFlag(archive, GameManagerIdTable().field_0x2050, DefId(g_unk_71729dbc00), &flag);
        SetGroupFlag(view, GameManagerIdTable().field_0x1148, DefId(g_unk_71729dbc00), &flag);
    }

    if (view->popup && view->popup->target)
        fn_7100b5ed84(static_cast<UnkPopUpComposition_ovb0085*>(view->popup->target), nullptr);
    if (view->tutorial && view->tutorial->target)
        fn_7100b8903c(static_cast<UnkTutorialComposition*>(view->tutorial->target), nullptr);
    fn_7101047068(&view->field_0xab0, groups);

    if (IsMode(self, "INGAME")) {
        fn_7100000790("Scenario.OnLoadGameFromSaveData", g_empty_text);
        fn_7100dfe36c(self);
        fn_7100ec6c58(Counters(), true);
    } else {
        fn_7100ec735c(reinterpret_cast<u8*>(Counters()));
        fn_7100000790("Scenario.OnLoadGameFromSaveData", g_empty_text);
        fn_7100dfe36c(self);
        fn_7100ec6c58(Counters(), false);
        f32 value = 0.0f;
        GetFloat(groups, GameManagerIdTable().field_0x1148, DefId(g_unk_7172758d70), &value);
        view->field_0x738 = value;
    }
}
