// CForcedMovementAreaComponent's unit: picks the area's push direction (+0xa0) from the player's movement when it
// is still zero, fixes it to +-1 for the two side modes, hands it to the movement, then gives the player's +0x1d8
// object a list of flag values. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/UnkAbility.h"
#include "game/UnkFlagListS7.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU437.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using unk_flag_list::UnkFlagList;
using unk_flag_list::UnkFlagListKey;

extern base::global::CStrId g_unk_717271fdd0 __attribute__((visibility("hidden")));
extern UnkFlagListKey g_unk_717271fdc8 __attribute__((visibility("hidden")));
char* fn_71010dcc58(char* p0, u32 p1);

struct UnkAbilitySet;
bool fn_710030a7b8(UnkAbility* ability);

// The player's own object as far as it is read here.
struct UnkForcedPlayer_l7eaa40 {
    u8 pad_0x0[0x2b0];
    void* field_0x2b0;
    u8 pad_0x2b8[0x28];
    UnkAbilitySet* abilities;  // 0x2e0
};

struct UnkForcedMoveInfo_l7eaa40 {
    u8 pad_0x0[0x10c];
    CVector3D field_0x10c;
};

// The movement object the area pushes.
struct UnkForcedTarget_l7eaa40 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1d0];
    CVector3D field_0x1d8;
};

struct UnkForcedOwner_l7eaa40 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
};

struct UnkForcedArea_l7eaa40 {
    u8 pad_0x0[0x18];
    UnkForcedOwner_l7eaa40* field_0x18;
    u8 pad_0x20[0x20];
    u32 mode;  // 0x40
    u8 pad_0x44[0x5c];
    CVector2D field_0xa0;
};

struct UnkForcedActor_l7eaa40 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x170];
    void* field_0x1d8;
    u8 pad_0x1e0[0x10];
    UnkForcedMoveInfo_l7eaa40* field_0x1f0;
    u8 pad_0x1f8[8];
    UnkForcedTarget_l7eaa40* field_0x200;
};

static inline bool IsNearZero(f32 v) {
    return (v - 0.001f <= 0.0f) & (v + 0.001f >= 0.0f);
}

static inline bool Contains(const UnkFlagList::Node* n, u32 value) {
    for (; n; n = n->next)
        if (n->value == value)
            return true;
    return false;
}

static inline void AddUnlessListed(UnkFlagList& list, const UnkFlagList& skip, u32 value) {
    if (!Contains(skip.head, value))
        list.PushBack(value);
}

void fn_71007eaa40(UnkForcedArea_l7eaa40* self, UnkForcedActor_l7eaa40* actor) {
    UnkForcedTarget_l7eaa40* target = actor->field_0x200;
    UnkForcedPlayer_l7eaa40* player = reinterpret_cast<UnkForcedPlayer_l7eaa40*>(fn_7100dec788(g_unk_7101d47310));
    if (UnkAbilitySet* abilities = player->abilities) {
        UnkAbility* ability = fn_71003012f8(abilities, fn_7100308c74());
        if (ability && fn_710009d50c(ability->vf_0x0(), fn_7100306914()) && fn_710030a7b8(ability))
            return;
    }
    if (player && player->field_0x2b0)
        fn_7100352b14(player->field_0x2b0, nullptr, 1);

    CVector2D* dir = &self->field_0xa0;
    if (dir->x - g_unk_7101647774 <= g_unk_7101647780.x && dir->x + g_unk_7101647774 >= g_unk_7101647780.x &&
        dir->y - g_unk_7101647774 <= g_unk_7101647780.y && dir->y + g_unk_7101647774 >= g_unk_7101647780.y) {
        bool grounded = false;
        if (target && fn_710009d50c(target->refl_GetDynamicClass(), fn_71009dda1c()))
            grounded = fn_71009e12d0(target);
        CVector2D result = {0.0f, 0.0f};
        UnkForcedMoveInfo_l7eaa40* info = actor->field_0x1f0;
        if (grounded | IsNearZero(info->field_0x10c.x)) {
            if (target && fn_710009d50c(target->refl_GetDynamicClass(), fn_710093b204())) {
                CVector2D projected;
                fn_710007b430(&projected, &target->field_0x1d8);
                result = projected;
            } else {
                UnkForcedOwner_l7eaa40* owner = self->field_0x18;
                CVector3D delta = {owner->field_0x44 - actor->field_0x44, owner->field_0x54 - actor->field_0x54,
                                   owner->field_0x64 - actor->field_0x64};
                fn_710007b444(&result, reinterpret_cast<const UnkVec3*>(&delta));
            }
        } else {
            fn_710007b444(&result, reinterpret_cast<const UnkVec3*>(&info->field_0x10c));
        }
        self->field_0xa0.y = 0.0f;
        self->field_0xa0.x = result.x >= 0.0f ? 1.0f : -1.0f;
    }
    if (self->mode == 1)
        self->field_0xa0 = {1.0f, 0.0f};
    else if (self->mode == 2)
        self->field_0xa0 = {-1.0f, 0.0f};
    fn_71010db848(reinterpret_cast<UnkForcedMovementTarget_A5_b68*>(target), &g_unk_717271fdd0, dir);

    void* grabbed = actor->field_0x1d8;
    UnkFlagList kept;
    kept.PushBack(0x4);
    kept.PushBack(0x10);
    kept.PushBack(0x100000);
    UnkFlagList list;
    AddUnlessListed(list, kept, 0x1);
    AddUnlessListed(list, kept, 0x2);
    AddUnlessListed(list, kept, 0x4);
    AddUnlessListed(list, kept, 0x10);
    AddUnlessListed(list, kept, 0x20);
    AddUnlessListed(list, kept, 0x40);
    AddUnlessListed(list, kept, 0x80);
    AddUnlessListed(list, kept, 0x100);
    AddUnlessListed(list, kept, 0x200);
    AddUnlessListed(list, kept, 0x400);
    AddUnlessListed(list, kept, 0x800);
    AddUnlessListed(list, kept, 0x1000);
    AddUnlessListed(list, kept, 0x2000);
    AddUnlessListed(list, kept, 0x4000);
    AddUnlessListed(list, kept, 0x8000);
    AddUnlessListed(list, kept, 0x10000);
    AddUnlessListed(list, kept, 0x20000);
    AddUnlessListed(list, kept, 0x40000);
    AddUnlessListed(list, kept, 0x80000);
    AddUnlessListed(list, kept, 0x100000);
    AddUnlessListed(list, kept, 0x200000);
    AddUnlessListed(list, kept, 0x400000);
    fn_71008724f8(grabbed, &g_unk_717271fdc8, &list, false, false, false, false);

    if (actor->field_0x200) {
        void* owner = self->field_0x18;
        bool flag = fn_71007ea250(reinterpret_cast<UnkWeakTarget*>(owner)) ? true : fn_71004056fc(owner) != nullptr;
        fn_71010dcc58(reinterpret_cast<char*>(actor->field_0x200), flag);
    }
}
