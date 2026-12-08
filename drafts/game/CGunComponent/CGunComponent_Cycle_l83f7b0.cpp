// CGunComponent unit (tools/tu_map.py unit 1304): switches to the next selectable weapon group after the
// current one (the alternative groups when the alternative weapon is in use, the main groups otherwise).
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CGunComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkGunWeapon_l83f7b0 {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18(); virtual void vf_0x20(); virtual void vf_0x28();
    virtual bool IsSelectable();  // 0x30
    u8 pad_0x8[0x18];
    CStrId id;  // 0x20
};

using UnkGunWeaponGroup_l83f7b0 = CRntVector<UnkGunWeapon_l83f7b0*>;

struct UnkGunComponent_l83f7b0 {
    u8 pad_0x0[0x30];
    UnkOwner* owner;  // 0x30
    u8 pad_0x38[0x90];
    CRntVector<UnkGunWeaponGroup_l83f7b0> primary;    // 0xc8
    CRntVector<UnkGunWeaponGroup_l83f7b0> secondary;  // 0xf0
    UnkGunWeapon_l83f7b0* alt;   // 0x118
    UnkGunWeapon_l83f7b0* main;  // 0x120
    bool use_alt;                // 0x128
    u8 pad_0x129[0xef];
    bool locked;  // 0x218
};
static_assert(__builtin_offsetof(UnkGunComponent_l83f7b0, locked) == 0x218, "layout");

// The player that owns a gun.
struct UnkGunOwner_l83f7b0 {
    u8 pad_0x0[0x2a8];
    UnkSamusGunComponent_b50* gun;  // 0x2a8
};

// An ability of the player's set, with its state.
struct UnkAbilityStateLink_l83f7b0 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkGunAbility_l83f7b0 {
    u8 pad_0x0[0x20];
    UnkAbilityStateLink_l83f7b0* link;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4
};

// Resizes the group vector to `n` groups (out of line).
void fn_71008419cc(CRntVector<UnkGunWeaponGroup_l83f7b0>* groups, u32 n);

// Makes sure group `index` exists, growing the vector by its step first.
static inline void GrowGroupsTo(CRntVector<UnkGunWeaponGroup_l83f7b0>& groups, u32 index) {
    if (groups.grow_on_access && groups.count <= index) {
        if (groups.capacity <= index && groups.step != 0)
            groups.Reserve((index / groups.step + 1) * groups.step);
        fn_71008419cc(&groups, index + 1);
    }
}

bool fn_710083f7b0(UnkSamusGunComponent_b50* gun) {
    UnkGunComponent_l83f7b0* self = reinterpret_cast<UnkGunComponent_l83f7b0*>(gun);
    for (;;) {
        UnkOwner* player = fn_7100defcd4(g_unk_7101d47310);
        if (self->owner == player)
            break;
        gun = reinterpret_cast<UnkGunOwner_l83f7b0*>(player)->gun;
        self = reinterpret_cast<UnkGunComponent_l83f7b0*>(gun);
    }
    if (self->locked)
        return false;

    if (!self->use_alt) {
        if (self->main || self->secondary.count < 2)
            return false;
        UnkGunWeaponGroup_l83f7b0* first = self->secondary.data;
        UnkGunWeaponGroup_l83f7b0* group = first + 1;
        do {
            if (group->data[0]->IsSelectable()) {
                UnkGunWeapon_l83f7b0* weapon = group->data[0];
                if (!weapon)
                    return false;
                return fn_710083f32c(gun, &weapon->id, false, false, false);
            }
            UnkGunWeaponGroup_l83f7b0* next = group + 1;
            group = next == self->secondary.data + self->secondary.count ? self->secondary.data : next;
        } while (group != first);
        return false;
    }

    bool charged = false;
    if (UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(fn_7100df5440(g_unk_7101d47310))) {
        UnkGunAbility_l83f7b0* ability = reinterpret_cast<UnkGunAbility_l83f7b0*>(
            fn_71003012f8(abilities, reinterpret_cast<u64>(&GameManagerIdTable().field_0xf18)));
        if (ability) {
            s32 state = ability->state;
            if (state == 7)
                state = ability->link ? ability->link->state : 7;
            charged = state == 6;
        }
    }

    UnkGunWeaponGroup_l83f7b0* begin = self->primary.data;
    UnkGunWeaponGroup_l83f7b0* end = begin + self->primary.count;
    UnkGunWeaponGroup_l83f7b0* current = end;
    if (UnkGunWeapon_l83f7b0* alt = self->alt) {
        for (UnkGunWeaponGroup_l83f7b0* group = begin; group != end; ++group) {
            UnkGunWeapon_l83f7b0** last = group->end();
            for (UnkGunWeapon_l83f7b0** it = group->begin(); it != last; ++it)
                if (*it == alt)
                    current = group;
        }
    } else {
        current = begin;
    }
    if (current == end)
        return false;

    UnkGunWeaponGroup_l83f7b0* group = current + 1 == end ? begin : current + 1;
    for (; group != current;) {
        if (group->data[0]->IsSelectable()) {
            bool skip = false;
            if (charged) {
                UnkGunWeapon_l83f7b0* weapon = group->data[0];
                GrowGroupsTo(self->primary, 1);
                skip = weapon == self->primary.data[0].GrowAt(0);
            }
            if (!skip) {
                UnkGunWeapon_l83f7b0* weapon = group->data[0];
                if (!weapon)
                    return false;
                return fn_710083f32c(gun, &weapon->id, true, false, false);
            }
        }
        UnkGunWeaponGroup_l83f7b0* next = group + 1;
        group = next == self->primary.data + self->primary.count ? self->primary.data : next;
    }
    return false;
}
