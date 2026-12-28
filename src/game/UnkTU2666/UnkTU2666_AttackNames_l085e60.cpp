// Unit 2666 (Lua bindings): returns a table ("t") mapping the name of each attack of the current
// target known to the lazily created manager g_unk_71726af468 to that name's text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAttack.h"
#include "game/PropertyBag.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

// The AI component as this function sees it: the attacks registered with it.
struct UnkAttackOwner_l085e60 {
    u8 pad_0x0[0x1618];
    base::UnkCountedArray<CAttack*, 32> attacks;  // 0x1618, the capacity is not known
};
static_assert(__builtin_offsetof(UnkAttackOwner_l085e60, attacks) == 0x1618, "attacks");

struct UnkTargetInfo_l085e60 {
    u8 pad_0x0[0x240];
    UnkAttackOwner_l085e60* owner;  // 0x240
};

struct UnkTarget_l085e60 {
    u8 pad_0x0[0x10];
    UnkTargetInfo_l085e60* info;  // 0x10
};

// The manager as this function sees it: its current target first.
struct UnkManagerView_l085e60 {
    UnkTarget_l085e60* target;  // 0x0
};

static inline UnkManager_71726af468* GetManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// The attack's name id.
static inline const CStrId& AttackName(CAttack* attack) {
    return *reinterpret_cast<const CStrId*>(fn_7100360890(attack));
}

s32 fn_7101085e60(lua_State* L) {
    PropertyBag bag;
    UnkTarget_l085e60* target = reinterpret_cast<UnkManagerView_l085e60*>(GetManager())->target;
    if (target && target->info) {
        if (UnkAttackOwner_l085e60* owner = target->info->owner) {
            for (CAttack** it = owner->attacks.begin(); it != owner->attacks.end(); ++it) {
                CStrId key(AttackName(*it));
                fn_710050e4dc(&bag, key, AttackName(*it).Text());
            }
        }
    }
    return fn_71010c0b40(L, "t", &bag);
}
