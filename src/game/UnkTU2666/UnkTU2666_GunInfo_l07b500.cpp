// UnkTU2666 (lua bindings): pushes to Lua a table describing the player's gun: whether an ability is in
// state 6, the gun's kind, primary or secondary, each gun's id and whether it is unlocked, the gun count
// and the current gun's name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>

#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CDroppableComponent.h"
#include "game/CGunComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkAbility.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

char* fn_710084087c(char* p0);

// The keys the table is written under.
extern CStrId g_unk_7172a01930 __attribute__((visibility("hidden")));     // the gun's kind
extern CStrId g_unk_7172a01938 __attribute__((visibility("hidden")));     // primary or secondary
extern CStrId g_unk_7172a01940[2] __attribute__((visibility("hidden")));  // the gun count, the gun's name
extern CStrId g_unk_7172a01950 __attribute__((visibility("hidden")));     // the ability in state 6
// The names of the gun's kinds 0 to 3.
extern const char* const g_unk_7101caf258[] __attribute__((visibility("hidden")));

// The player as this function reads it.
struct UnkPlayer_l07b500 {
    u8 pad_0x0[0x2e0];
    UnkAbilitySet* abilities;
};

struct UnkAbilitySub_l07b500 {
    u8 pad_0x0[0x10];
    s32 state;
};

// An ability: its state, or while that is 7 the state of its object at 0x20 (7 when there is none).
struct UnkAbility_l07b500 {
    u8 pad_0x0[0x20];
    UnkAbilitySub_l07b500* sub;
    u8 pad_0x28[0x8c];
    s32 state;

    s32 GetState() const {
        if (state == 7)
            return sub ? sub->state : 7;
        return state;
    }
};
static_assert(__builtin_offsetof(UnkAbility_l07b500, state) == 0xb4, "state");

// One gun of a list.
struct UnkGunItem_l07b500 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool IsUnlocked();
    u8 pad_0x8[0x18];
    CStrId name;
};
static_assert(__builtin_offsetof(UnkGunItem_l07b500, name) == 0x20, "name");

struct UnkGunEntry_l07b500 {
    UnkGunItem_l07b500** item;
    u8 pad_0x8[0x20];
};
static_assert(sizeof(UnkGunEntry_l07b500) == 0x28, "entry");

struct UnkGunList_l07b500 {
    UnkGunEntry_l07b500* data;
    u32 count;

    UnkGunEntry_l07b500* begin() const { return data; }
    UnkGunEntry_l07b500* end() const { return data + count; }
};

// The gun component as this function reads it.
struct UnkGun_l07b500 {
    u8 pad_0x0[0x134];
    s32 kind;
};

template <char* (*GetList)(char*)>
static inline UnkGunList_l07b500* Guns(UnkGun_l07b500* gun) {
    return reinterpret_cast<UnkGunList_l07b500*>(GetList(reinterpret_cast<char*>(gun)));
}

int fn_710107b500(lua_State* L) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return 0;
    PropertyBag bag;
    UnkGun_l07b500* gun = static_cast<UnkGun_l07b500*>(fn_71007bad34(player));
    if (gun) {
        bool in_state6 = false;
        if (UnkAbilitySet* abilities = reinterpret_cast<UnkPlayer_l07b500*>(player)->abilities) {
            UnkAbility* ability =
                fn_71003012f8(abilities, GameManagerIdTable().field_0xf18);
            if (ability)
                in_state6 = reinterpret_cast<UnkAbility_l07b500*>(ability)->GetState() == 6;
        }
        fn_710050f4ac(&bag, g_unk_7172a01950, in_state6);

        s32 kind = gun->kind;
        const char* kind_name = g_empty_text;
        if (static_cast<u32>(kind) <= 3)
            kind_name = g_unk_7101caf258[kind];
        fn_710050e4dc(&bag, g_unk_7172a01930, kind_name);

        // Each gun of the active list: its id and whether it is unlocked.
        u32 count = 0;
        if (fn_710084088c(reinterpret_cast<UnkSamusGunComponent_b50*>(gun))) {
            fn_710050e4dc(&bag, g_unk_7172a01938, "Secondary");
            s32 number = 1;
            for (UnkGunEntry_l07b500* it = Guns<fn_7100840884>(gun)->begin(); it != Guns<fn_7100840884>(gun)->end();
                 ++it, ++number) {
                char text[32];
                {
                    sprintf(text, "GunID%d", number);
                    CStrId key(text, true);
                    fn_710050e4dc(&bag, key, (*it->item)->name.Text());
                }
                {
                    sprintf(text, "GunUnlocked%d", number);
                    CStrId key(text, true);
                    fn_710050f4ac(&bag, key, (*it->item)->IsUnlocked());
                }
                count = number;
            }
        } else {
            fn_710050e4dc(&bag, g_unk_7172a01938, "Primary");
            s32 number = 1;
            for (UnkGunEntry_l07b500* it = Guns<fn_710084087c>(gun)->begin(); it != Guns<fn_710084087c>(gun)->end();
                 ++it, ++number) {
                char text[32];
                {
                    sprintf(text, "GunID%d", number);
                    CStrId key(text, true);
                    fn_710050e4dc(&bag, key, (*it->item)->name.Text());
                }
                {
                    sprintf(text, "GunUnlocked%d", number);
                    CStrId key(text, true);
                    fn_710050f4ac(&bag, key, (*it->item)->IsUnlocked());
                }
                count = number;
            }
        }
        fn_7100aa3b9c(&bag, g_unk_7172a01940[0], count);
        fn_710050e4dc(&bag, g_unk_7172a01940[1], fn_71008407fc(reinterpret_cast<UnkGunComponent*>(gun))->Text());
    }
    return fn_71010c0b40(L, "t", &bag);
}
