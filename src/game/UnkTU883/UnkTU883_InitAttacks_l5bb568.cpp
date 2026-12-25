// CHydrogigaAIComponent's unit (tools/tu_map.py unit 883): initialisation. Keeps the class data, registers the
// five attacks and, unless LUA:HYDROGIGA_DEAD is set, links with the sub-area manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU883.h"
#include "types.h"

#include <new>

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkHydrogigaStub_l5bb568;

struct UnkHydrogigaAttack;
void fn_71005b3978(UnkHydrogigaAttack* self, ReflectedObject* arg);
void CHydrogigaMaelstormAttack_InitAndAddTentacleIds(UnkHydrogigaAttack* self, ReflectedObject* arg);
void fn_71005b542c(UnkHydrogigaAttack* self, ReflectedObject* arg);
void CHydrogigaTentacleBashAttack_InitFromCharClass(UnkHydrogigaAttack* self, ReflectedObject* arg);
void CHydrogigaTongueSwirlAttack_InitFromCharClass(UnkHydrogigaAttack* self, ReflectedObject* arg);

// CCharClassHydrogigaAIComponent: the class data of each attack.
struct UnkHydrogigaCharClass_l5bb568 : ReflectedObject {
    u8 pad_0x8[0x738 - 0x8];
    u8 field_0x738[0x830 - 0x738];
    u8 maelstorm[0x920 - 0x830];  // +0x830
    u8 field_0x920[0xa98 - 0x920];
    u8 tentacle_bash[0xb88 - 0xa98];  // +0xa98
    u8 tongue_swirl[0x8];             // +0xb88
};

// The component's attacks, as they are registered: a count, then the elements' raw storage (only 4-aligned).
struct UnkHydrogigaAttackList_l5bb568 {
    u32 count;
    u8 storage[8 * sizeof(UnkHydrogigaAttack*)];

    UnkHydrogigaAttack** Items() { return reinterpret_cast<UnkHydrogigaAttack**>(storage); }

    void Add(UnkHydrogigaAttack* attack) {
        new (&Items()[count]) UnkHydrogigaAttack*(attack);
        ++count;
    }
};

// The component's link into the sub-area manager's list.
struct UnkSubAreaManager_l5bb568 {
    u8 pad_0x0[0xa60];
    u8 list[0x8];  // +0xa60
};

struct UnkHydrogigaLink_l5bb568 {
    void* list;

    void Connect(UnkSubAreaManager_l5bb568* manager) {
        if (list) {
            fn_71005c4828(list, &list);
            list = nullptr;
        }
        list = manager->list;
        fn_71005c41bc(list, reinterpret_cast<UnkCallback_ac3184*>(this));
    }
};

struct UnkHydrogigaAI_l5bb568 {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // +0x10
    u8 pad_0x18[0x1618 - 0x18];
    UnkHydrogigaAttackList_l5bb568 attacks;  // +0x1618
    u8 pad_0x165c[0x149a0 - 0x165c];
    UnkHydrogigaCharClass_l5bb568* char_class;  // +0x149a0
    u8 pad_0x149a8[0x14dd8 - 0x149a8];
    UnkHydrogigaLink_l5bb568 registration;  // +0x14dd8
    u8 pad_0x14de0[0x14e00 - 0x14de0];
    u8 attack_0[0x90];  // +0x14e00
    u8 attack_1[0x68];  // +0x14e90
    u8 attack_2[0x78];  // +0x14ef8
    u8 attack_3[0x68];  // +0x14f70
    u8 attack_4[0x8];   // +0x14fd8
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb568, char_class) == 0x149a0, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bb568, attack_4) == 0x14fd8, "layout");

// An embedded attack, and the part of the class data it is initialised from.
static inline UnkHydrogigaAttack* Attack(u8* storage) {
    return reinterpret_cast<UnkHydrogigaAttack*>(storage);
}

static inline ReflectedObject* Data(u8* part) {
    return reinterpret_cast<ReflectedObject*>(part);
}

static inline UnkSubAreaManager_l5bb568* SubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_l5bb568*>(manager);
}

// `arg` reaches the base step untouched.
bool fn_71005bb568(UnkHydrogigaStub_l5bb568* stub, void* arg) {
    UnkHydrogigaAI_l5bb568* self = reinterpret_cast<UnkHydrogigaAI_l5bb568*>(stub);
    UnkHydrogigaCharClass_l5bb568*& char_class = self->char_class;
    // Read as a flag here, as a word by the other callers.
    bool result = reinterpret_cast<bool (*)(UnkBossAIComponent*, void*)>(fn_71003ac8f4)(
        reinterpret_cast<UnkBossAIComponent*>(self), arg);
    ReflectedObject* object = self->object;
    char_class = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71005b8aac())
                     ? static_cast<UnkHydrogigaCharClass_l5bb568*>(object)
                     : nullptr;
    self->attacks.Add(Attack(self->attack_0));
    fn_71005b3978(Attack(self->attack_0), Data(char_class->field_0x738));
    self->attacks.Add(Attack(self->attack_1));
    CHydrogigaMaelstormAttack_InitAndAddTentacleIds(Attack(self->attack_1), Data(char_class->maelstorm));
    self->attacks.Add(Attack(self->attack_2));
    fn_71005b542c(Attack(self->attack_2), Data(char_class->field_0x920));
    self->attacks.Add(Attack(self->attack_3));
    CHydrogigaTentacleBashAttack_InitFromCharClass(Attack(self->attack_3), Data(char_class->tentacle_bash));
    self->attacks.Add(Attack(self->attack_4));
    CHydrogigaTongueSwirlAttack_InitFromCharClass(Attack(self->attack_4), Data(char_class->tongue_swirl));

    UnkGameManager* manager = g_unk_7101d47310;
    UnkGameManagerSub_0x608* scenario = manager->field_0x608;
    CBlackboard* blackboard = &manager->field_0x968;
    UnkStrIdHandle key(CStrId("LUA:HYDROGIGA_DEAD", true));
    bool dead = false;
    {
        CStrId section = fn_71011a2fbc(scenario);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_710006d11c(s, &key.id, &dead);
    }
    if (!dead)
        self->registration.Connect(SubAreaManager());
    return result;
}
