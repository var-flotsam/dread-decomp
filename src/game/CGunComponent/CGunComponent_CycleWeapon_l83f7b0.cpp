// CGunComponent unit (tools/tu_map.py unit 1304): switches to the next selectable weapon group after the
// current one (the alternative groups when the alternative weapon is in use, the main groups otherwise).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

template <class T>
struct UnkIter_l83f7b0 {
    T* ptr;

    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    UnkIter_l83f7b0& operator++() {
        ++ptr;
        return *this;
    }
    bool operator==(const UnkIter_l83f7b0& other) const { return ptr == other.ptr; }
    bool operator!=(const UnkIter_l83f7b0& other) const { return ptr != other.ptr; }
};

template <class T>
static inline UnkIter_l83f7b0<T> Begin(CRntVector<T>& list) {
    return {list.data};
}

template <class T>
static inline UnkIter_l83f7b0<T> End(CRntVector<T>& list) {
    return {list.data + list.count};
}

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
    UnkOwner* player = fn_7100defcd4(g_unk_7101d47310);
    if (self->owner != player)
        return fn_710083f7b0(reinterpret_cast<UnkGunOwner_l83f7b0*>(player)->gun);
    if (self->locked)
        return false;

    if (!self->use_alt) {
        UnkGunWeapon_l83f7b0* main = self->main;
        const u32 count = self->secondary.count;
        if (main || count < 2)
            return false;
        UnkIter_l83f7b0<UnkGunWeaponGroup_l83f7b0> first = Begin(self->secondary);
        UnkIter_l83f7b0<UnkGunWeaponGroup_l83f7b0> group = first;
        ++group;
        if (group == End(self->secondary))
            group = Begin(self->secondary);
        while (group != first) {
            if (group->data[0]->IsSelectable()) {
                UnkGunWeapon_l83f7b0* weapon = group->data[0];
                if (!weapon)
                    return false;
                return fn_710083f32c(gun, &weapon->id, false, false, false);
            }
            ++group;
            if (group == End(self->secondary))
                group = Begin(self->secondary);
        }
        return false;
    }

    bool charged = false;
    if (UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(fn_7100df5440(g_unk_7101d47310))) {
        UnkGunAbility_l83f7b0* ability = reinterpret_cast<UnkGunAbility_l83f7b0*>(
            fn_71003012f8(abilities, GameManagerIdTable().field_0xf18));
        if (ability) {
            s32 state = ability->state;
            if (state == 7)
                state = ability->link ? ability->link->state : 7;
            charged = state == 6;
        }
    }

    UnkIter_l83f7b0<UnkGunWeaponGroup_l83f7b0> current = End(self->primary);
    if (UnkGunWeapon_l83f7b0* alt = self->alt) {
        for (UnkIter_l83f7b0<UnkGunWeaponGroup_l83f7b0> group = Begin(self->primary); group != End(self->primary); ++group) {
            for (UnkIter_l83f7b0<UnkGunWeapon_l83f7b0*> it = Begin(*group); it != End(*group); ++it)
                if (*it == alt)
                    current = group;
        }
    } else {
        current = Begin(self->primary);
    }
    if (current == End(self->primary))
        return false;

    UnkIter_l83f7b0<UnkGunWeaponGroup_l83f7b0> group = current;
    ++group;
    if (group == End(self->primary))
        group = Begin(self->primary);
    while (group != current) {
        if (group->data[0]->IsSelectable()) {
            bool skip = false;
            if (charged) {
                UnkGunWeapon_l83f7b0* weapon = group->data[0];
                GrowGroupsTo(self->primary, 1);
                skip = weapon == self->primary.data[1].GrowAt(0);
            }
            if (!skip) {
                UnkGunWeapon_l83f7b0* weapon = group->data[0];
                if (!weapon)
                    return false;
                return fn_710083f32c(gun, &weapon->id, true, false, false);
            }
        }
        ++group;
        if (group == End(self->primary))
            group = Begin(self->primary);
    }
    return false;
}
