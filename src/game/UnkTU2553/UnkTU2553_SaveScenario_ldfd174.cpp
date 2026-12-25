// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): saves the game for the scenario and start
// point given: brings the blackboards up to date, copies the reserve tanks' flags to the profile's one, stores the
// callback and starts the save (fn_7100dfde4c), whose ticket it returns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/UnkAtExit.h"
#include "base/UnkDefaultAllocator.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CReserveTankInfo.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModeFlags.h"
#include "game/UnkSaveGamePair_b54.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU39.h"
#include "game/UnkTU83.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// Statics of this TU that aren't reconstructed: padding that puts the two names at their original offset in the
// TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x28];
alignas(8) char unk_statics_1[0x28];
alignas(8) char unk_statics_2[0x28];
alignas(8) char unk_statics_3[0x28];
alignas(8) char unk_statics_4[0x28];
alignas(8) char unk_statics_5[0x28];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0xf0 bytes of statics between the two names' guards and the names
void refl_UnkStaticsUse_7100dfd174(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = &unk_statics_anchor;
}

struct UnkCounters2571;
struct UnkIdHolder_b0188;
struct UnkStrVector;

void fn_7100ec6a24(UnkCounters2571* self, u32 index, u32 amount);
bool fn_7101046e78(CBlackboard* self, CBlackboard* other, bool a, bool b);
void fn_71011990e8(UnkIdHolder_b0188* self);
s32 fn_7100dfde4c(UnkGameManager* manager);

// A definition's qualified id (game/UnkGameBlackboard.h), built on first use.
struct UnkDef_7100fc4b34 : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};

static inline const CGameBBPropID& Qid(UnkDef_7100fc4b34& def) {
    if (def.qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&def.qid, &def, base::global::CStrId::Empty());
    return def.qid;
}

// The object a section belongs to.
struct UnkSectionOwner_ldfd174 {
    u8 pad_0x0[0x60];
    bool changed;
};

// A list of names (base::global::CRntVector's layout).
struct UnkNameList_ldfd174 {
    CRntString* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkNameList_ldfd174(u32 step_, u32 flags_)
        : data(nullptr), count(0), capacity(0), step(step_), field_0x14(true), flags(flags_),
          allocator(GetDefaultAllocator()) {}
    void Free() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                CRntString_Destroy(&data[i]);
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
static_assert(sizeof(UnkNameList_ldfd174) == 0x28, "layout");

// The game manager's members the save uses (game/UnkGameManager.h leaves some as padding).
struct UnkSaveManager_ldfd174 {
    u8 pad_0x0[0x748];
    UnkSaveGamePair_b54 callback;  // 0x748
    u8 names[0x28];                // 0x758, a list of names
    u8 pad_0x780[0x48];
    nn::os::MutexType mutex;  // 0x7c8
    u8 pad_0x7e8[0x38];
    CBlackboard profile;  // 0x820
    u8 pad_0x910[0x58];
    CBlackboard current;  // 0x968
    u8 pad_0xa58[0x58];
    CBlackboard saved;  // 0xab0
    u8 pad_0xba0[0x58];
    CBlackboard slot;  // 0xbf8
    u8 pad_0xce8[0x14c0];
    base::DeferredSet<base::DeferredCallback<bool>> watchers;  // 0x21a8

    // Replaces the pending names and callback under the lock.
    void SetPending(UnkNameList_ldfd174* list, const UnkSaveGamePair_b54& new_callback) {
        fn_710006691c(&mutex);
        fn_71000e0524(reinterpret_cast<UnkStrVector*>(names), reinterpret_cast<UnkStrVector*>(list));
        UnkSaveGamePair_b54 copy = new_callback;
        callback.first = copy.first;
        callback.second = copy.second;
        fn_7100066920(&mutex);
    }
};
static_assert(__builtin_offsetof(UnkSaveManager_ldfd174, mutex) == 0x7c8, "layout");
static_assert(__builtin_offsetof(UnkSaveManager_ldfd174, profile) == 0x820, "layout");
static_assert(__builtin_offsetof(UnkSaveManager_ldfd174, slot) == 0xbf8, "layout");
static_assert(__builtin_offsetof(UnkSaveManager_ldfd174, watchers) == 0x21a8, "layout");

template <class T, u64 Size, void (*Ctor)(T*)>
static inline T* Singleton_ldfd174(T*& instance) {
    T* p = instance;
    if (!p) {
        p = static_cast<T*>(AllocateObject(Size, 0x3f));
        Ctor(p);
        instance = p;
    }
    return p;
}

// Marks the section `key` names, and the object behind it, as changed.
static inline void MarkChanged(CBlackboard* blackboard, const CStrId& key) {
    CBlackboard::CSection* section = fn_71010472e0(blackboard, key);
    section->data.field_0x38 = true;
    if (auto* owner = static_cast<UnkSectionOwner_ldfd174*>(section->field_0x10))
        owner->changed = true;
}

// Reads the flag `name` names in a blackboard section into `out`, when the section exists.
static inline void ReadFlag(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &name.id, out);
}

// Stores the flag `value` points to under `name` in a blackboard section, unless the blackboard is locked.
static inline void WriteFlag(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

// CLEANUP(steering): padding: the unit's unwritten 0xf0 bytes of statics between the two names' guards and the names
s32 fn_7100dfd174(UnkGameManager* manager, CRntString* name, CRntString* tag, bool flag, bool e,
                  const UnkSaveGamePair_b54& extra) {
    if (g_unk_71726bc570->field_0xb8)
        return 0x7fffffff;

    auto* self = reinterpret_cast<UnkSaveManager_ldfd174*>(manager);
    static CRntString s_intro_end("IntroEnd");
    static CRntString s_first_start("StartPoint0");
    if (CRntString_KeysDiffer(name, &s_intro_end) && CRntString_KeysDiffer(tag, &s_first_start))
        fn_7100ec6a24(reinterpret_cast<UnkCounters2571*>(
                          Singleton_ldfd174<u8, 0x10, fn_7100ec65fc>(g_unk_71726bc558)),
                      2, 1);
    MarkChanged(&self->current, g_unk_7172a0bc98);
    MarkChanged(&self->saved, g_unk_7172a0bc98);
    fn_7100dfc0c8(manager, reinterpret_cast<const base::UnkNamedEntry*>(name),
                  reinterpret_cast<const base::UnkNamedEntry*>(tag), flag, false, e, true, 0, 1);
    fn_7101203768(Singleton_ldfd174<UnkUserDataOwner, 0x2b8, fn_710120320c>(g_unk_7101d47308));
    fn_7100dee46c(manager);
    {
        bool saving = true;
        fn_71000303c0(&self->watchers, &saving);
    }
    fn_7101046e78(&self->slot, &self->saved, true, false);
    fn_7101047178(&self->saved);

    // The reserve tanks' flags go to the profile (false when the slot has none).
    bool flag_value;
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbc40), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbc40), &flag_value);
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbc80), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbc80), &flag_value);
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbcc0), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbcc0), &flag_value);
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbd00), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbd00), &flag_value);
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbd40), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbd40), &flag_value);
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbd80), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbd80), &flag_value);
    flag_value = false;
    ReadFlag(&self->slot, GameManagerIdTable().field_0x1148, Qid(g_unk_71729dbc00), &flag_value);
    WriteFlag(&self->profile, GameManagerIdTable().field_0x2050, Qid(g_unk_71729dbc00), &flag_value);
    {
        UnkNameList_ldfd174 none(10, 0xf);
        self->SetPending(&none, extra);
        none.Free();
    }
    s32 ticket = fn_7100dfde4c(manager);
    fn_71011990e8(static_cast<UnkIdHolder_b0188*>(g_unk_7101d47330));
    return ticket;
}
