// Unit 2553 (CGameManager::CTunableGameManager): finishes loading a scenario: notifies the load callback and the
// GUI flags, starts the scenario, wakes the managers, re-reads the cooldown flags and calls the script.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/UnkAtExit.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CScenario.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkCooldownManager_ldf2b68.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

struct UnkPopUpComposition_ovb0085;
struct UnkPopUpEvent_ovb0085;

void fn_7100e01978(UnkGameManager* self);
void fn_71011a4050(UnkGameManagerSub_0x608* scenario);
void fn_7100e06220(void* self, void* source);
struct UnkMinimapManager_le99ff8;
void fn_7100e99ff8(UnkMinimapManager_le99ff8* self);
void fn_7100d46c58(UnkManager_7100863a8c* self);
void fn_7100daa2a8(UnkManager_71726af468* self);
void fn_7100eee1f4(void* self);
void fn_7100dcd78c(UnkModeFlags* flags);
char* fn_7100f0ca94(char* self);
char* fn_7100f0ecfc(char* self);

// A callback: its object and the function that is called with it.
struct UnkLoadCallback_le0203c {
    void* object;
    void (*call)(void* object, void* scenario, void* record);
};

// A GUI flag reference: its +0x10 holds the composition.
struct UnkGuiFlag_le0203c {
    u8 pad_0x0[0x10];
    void* composition;
};

struct UnkLoadManager_le0203c {
    u8 pad_0x0[0x38];
    char field_0x38[1];
    u8 pad_0x39[0x4a0 - 0x39];
    u8 field_0x4a0[1];
    u8 pad_0x4a1[0x5b8 - 0x4a1];
    UnkLoadCallback_le0203c* field_0x5b8;
    u8 pad_0x5c0[0x608 - 0x5c0];
    UnkGameManagerSub_0x608* field_0x608;
    u8 pad_0x610[0x968 - 0x610];
    CBlackboard blackboard;  // 0x968
    u8 pad_0xa58[0x1e28 - 0xa58];
    UnkFlagWatchers_ldf2b68 cooldown_watchers;  // 0x1e28
    UnkFlagWatchers_ldf2b68 field_0x1ea8;       // 0x1ea8
    u8 pad_0x1f28[0x2228 - 0x1f28];
    void* field_0x2228;
    u8 pad_0x2230[0x2258 - 0x2230];
    UnkGuiFlag_le0203c* field_0x2258;
    u8 pad_0x2260[0x10];
    UnkGuiFlag_le0203c* field_0x2270;
    u8 pad_0x2278[0x2441 - 0x2278];
    bool cooldown;      // 0x2441
    bool field_0x2442;  // 0x2442
    u8 pad_0x2443[0x2578 - 0x2443];
    u8 field_0x2578[1];
};
static_assert(__builtin_offsetof(UnkLoadManager_le0203c, cooldown_watchers) == 0x1e28, "layout");
static_assert(__builtin_offsetof(UnkLoadManager_le0203c, cooldown) == 0x2441, "layout");
static_assert(__builtin_offsetof(UnkLoadManager_le0203c, field_0x2578) == 0x2578, "layout");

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

// Reads the flag `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFlag_le0203c(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                    bool* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &qid.id, out);
}

void fn_7100e0203c(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkLoadManager_le0203c*>(manager);
    fn_7100f0ca94(self->field_0x38);
    fn_7100f0ecfc(self->field_0x38);
    if (UnkLoadCallback_le0203c* callback = self->field_0x5b8) {
        void* scenario = self->field_0x608;
        void* record = self->field_0x4a0;
        callback->call(callback->object, scenario, record);
    }
    if (UnkGuiFlag_le0203c* flag = self->field_0x2258)
        if (flag->composition)
            fn_7100b5ed84(static_cast<UnkPopUpComposition_ovb0085*>(flag->composition), nullptr);
    if (UnkGuiFlag_le0203c* flag = self->field_0x2270)
        if (flag->composition)
            fn_7100b8903c(static_cast<UnkTutorialComposition*>(flag->composition), nullptr);
    fn_71011a4050(self->field_0x608);
    fn_7100d46c58(Instance(g_unk_71726a4788, 0x6b0, fn_7100d46804));
    fn_7100e99ff8(static_cast<UnkMinimapManager_le99ff8*>(self->field_0x2228));
    fn_7100e01978(reinterpret_cast<UnkGameManager*>(self));
    fn_7100daa2a8(Instance(g_unk_71726af468, 0x2610, fn_7100da7e2c));
    fn_7100eee1f4(Instance(reinterpret_cast<void*&>(g_unk_7101d47360), 0xae8, fn_7100ee1f34));
    fn_7100e06220(self->field_0x2578, &self->field_0x608);

    self->cooldown = false;
    bool finished = false;
    CBlackboard* blackboard = &self->blackboard;
    ReadFlag_le0203c(blackboard, GameManagerIdTable().field_0x1148,
                     g_unk_7172759278, &finished);
    if (!finished) {
        ReadFlag_le0203c(blackboard, GameManagerIdTable().field_0x1148,
                         g_unk_7172759238, &self->cooldown);
        fn_71000303c0(&self->cooldown_watchers, &self->cooldown);
    }
    self->field_0x2442 = false;
    ReadFlag_le0203c(blackboard, GameManagerIdTable().field_0x1150,
                     g_unk_7172759178, &self->field_0x2442);
    fn_71000303c0(&self->field_0x1ea8, &self->field_0x2442);
    fn_7100000790("Scenario.OnLoadScenarioFinished", g_empty_text, false);
    fn_7100dcd78c(g_unk_71726bc570);
}
