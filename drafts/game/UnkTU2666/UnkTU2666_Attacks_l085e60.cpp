// Unit 2666 (Lua bindings): returns a table ("t") mapping the name of each attack of the current
// target known to the lazily created manager g_unk_71726af468 to that name's text. Names and layouts
// are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAttack.h"
#include "game/PropertyBag.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

// One attack slot; the slots sit on 4-byte boundaries.
struct __attribute__((packed, aligned(4))) UnkAttackSlot_l085e60 {
    CAttack* attack;
};

// A fixed array with its count first.
struct UnkAttackList_l085e60 {
    u32 count;                         // 0x0
    UnkAttackSlot_l085e60 slots[1];    // 0x4

    UnkAttackSlot_l085e60* begin() { return slots; }
    UnkAttackSlot_l085e60* end() { return slots + count; }
};

struct UnkAttackOwner_l085e60 {
    u8 pad_0x0[0x1618];
    UnkAttackList_l085e60 attacks;  // 0x1618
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
            UnkAttackSlot_l085e60* first = owner->attacks.begin();
            for (UnkAttackSlot_l085e60* it = first; it != first + owner->attacks.count; ++it) {
                CStrId key(AttackName(it->attack));
                fn_710050e4dc(&bag, key, AttackName(it->attack).Text());
            }
        }
    }
    return fn_71010c0b40(L, "t", &bag);
}
