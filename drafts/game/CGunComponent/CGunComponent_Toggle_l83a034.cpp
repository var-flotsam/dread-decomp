// CGunComponent unit: switches the gun between its two weapon slots (the player's gun follows along),
// unless the character class, the missile count or the current weapon forbid it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CGunComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassIgnoreSecondaryGun.h"
#include "types.h"

struct UnkGun_l83a034;

struct UnkGunWeapon_l83a034;
struct UnkGunWeaponVtable_l83a034 {
    u8 pad_0x0[0x30];
    bool (*vf_0x30)(UnkGunWeapon_l83a034*);
    u8 pad_0x38[0x1a8];
    f32 (*vf_0x1e0)(UnkGunWeapon_l83a034*);
};

struct UnkGunWeapon_l83a034 {
    const UnkGunWeaponVtable_l83a034* vtable;
    u8 pad_0x8[0x1869];
    u8 field_0x1871;  // 0x1871
};

struct UnkGunVtable_l83a034 {
    u8 pad_0x0[0x1a0];
    void (*vf_0x1a0)(UnkGun_l83a034*, bool);
    void (*vf_0x1a8)(UnkGun_l83a034*, UnkGunWeapon_l83a034*, bool, bool);
    void (*vf_0x1b0)(UnkGun_l83a034*, UnkGunWeapon_l83a034*, bool);
};

// The component the actor holds at +0x2b0.
struct UnkGunAmmoTarget_l83a034 {
    u8 pad_0x0[0x10];
    void* field_0x10;  // 0x10
};

struct UnkGunAmmo_l83a034 {
    u8 pad_0x0[0x680];
    UnkGunAmmoTarget_l83a034* field_0x680;  // 0x680
    f32 field_0x688;                        // 0x688
    u8 pad_0x68c[0x5];
    u8 field_0x691;  // 0x691
};

struct UnkGunWeaponList_l83a034 {
    UnkGunWeapon_l83a034** data;
};

struct UnkGun_l83a034 {
    void Lower(UnkGunWeapon_l83a034* weapon) { vtable->vf_0x1b0(this, weapon, true); }
    void Raise(UnkGunWeapon_l83a034* weapon, bool flag) { vtable->vf_0x1a8(this, weapon, true, flag); }

    const UnkGunVtable_l83a034* vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0xb8];
    UnkGunWeaponList_l83a034* secondary_data;  // 0xf0
    u8 pad_0xf8[0x20];
    UnkGunWeapon_l83a034* alt;   // 0x118
    UnkGunWeapon_l83a034* main;  // 0x120
    bool use_alt;                // 0x128
    bool field_0x129;            // 0x129
    u8 pad_0x12a[0x57];
    u8 field_0x181;  // 0x181
    u8 pad_0x182[0x96];
    u8 field_0x218;  // 0x218
};
static_assert(__builtin_offsetof(UnkGun_l83a034, secondary_data) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkGun_l83a034, field_0x218) == 0x218, "layout");

void fn_710083f7b0(UnkGun_l83a034* self);

static inline const CGameBBPropID& ItemId_l83a034(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// Whether the actor has missiles left; one without an inventory always does.
static inline bool HasMissiles_l83a034(UnkActor* actor) {
    UnkInventory* inventory = actor->field_0x270;
    return !inventory ||
        fn_7101142928(inventory, ItemId_l83a034(g_unk_717275a1d8)) != 0.0f;  // ITEM_WEAPON_MISSILE_CURRENT
}

void fn_710083a034(UnkGun_l83a034* self, bool on, bool flag) {
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310));
    if (self->actor != player) {
        fn_710083a034(static_cast<UnkGun_l83a034*>(player->field_0x2a8), on, flag);
        flag = false;
    }

    if (on && self->actor) {
        auto* char_class = static_cast<UnkAnimationComponent*>(self->actor->field_0x220);
        if (char_class && fn_710117b348(char_class, CCharClassIgnoreSecondaryGun::refl_GetClass()))
            return;
    }

    const bool has_ammo = HasMissiles_l83a034(self->actor);

    auto* ammo = static_cast<UnkGunAmmo_l83a034*>(self->actor->field_0x2b0);
    if (ammo) {
        const bool busy = on & (ammo->field_0x688 != 0.0f);
        if (!(has_ammo | !busy))
            return;
    }

    if (on && ammo && self->use_alt && ammo->field_0x680 && ammo->field_0x680->field_0x10 &&
        (self->field_0x181 || ammo->field_0x691)) {
        fn_710083d27c(reinterpret_cast<UnkSamusGunComponent_b50*>(self), true);
        return;
    }

    UnkGunWeapon_l83a034* alt = self->alt;
    UnkGunWeapon_l83a034* main = self->main;
    self->field_0x129 = !on;
    const u8 alt_flag = alt->field_0x1871;
    const bool usable = main->vtable->vf_0x30(main);
    if (!self->main || self->field_0x218 || (alt_flag != 0) != on || !self->alt || !usable)
        return;

    if (on) {
        self->Lower(self->alt);
        self->use_alt = false;
        UnkGunWeapon_l83a034* weapon = self->main;
        if (weapon && weapon->vtable->vf_0x1e0(weapon) <= 0.0f && self->main != self->secondary_data->data[0])
            fn_710083f7b0(self);
        self->Raise(self->main, flag);
    } else {
        self->Lower(self->main);
        self->use_alt = true;
        self->Raise(self->alt, flag);
    }
    self->vtable->vf_0x1a0(self, on);
}
