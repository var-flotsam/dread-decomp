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

struct UnkHeldGun_l83a034 : UnkGunWeapon_l83a034 {};

struct UnkComponent_l83a034;

struct UnkGunWeaponList_l83a034 {
    UnkGunWeapon_l83a034** data;
};

struct UnkGun_l83a034 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0(bool on);
    virtual void SetCurrent(UnkGunWeapon_l83a034* weapon, bool a, bool b);  // 0x1a8
    virtual void ReleaseCurrent(UnkGunWeapon_l83a034* weapon, bool a);       // 0x1b0

    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0xb8];
    UnkGunWeaponList_l83a034* secondary_data;  // 0xf0
    u8 pad_0xf8[0x20];
    UnkHeldGun_l83a034* alt;  // 0x118
    UnkHeldGun_l83a034* main;  // 0x120
    bool use_alt;                // 0x128
    bool field_0x129;            // 0x129
    u8 pad_0x12a[0x57];
    u8 field_0x181;  // 0x181
    u8 pad_0x182[0x96];
    bool field_0x218;  // 0x218
};
static_assert(__builtin_offsetof(UnkGun_l83a034, secondary_data) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkGun_l83a034, field_0x218) == 0x218, "layout");

bool fn_710083f7b0(UnkSamusGunComponent_b50* gun);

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

// Whether there is a main weapon and the flag at +0x218 is clear.
static inline bool IsFree(UnkGun_l83a034* self) {
    UnkGunWeapon_l83a034* gun = self->main;
    return gun && !self->field_0x218;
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

    UnkComponent_l83a034* component = static_cast<UnkComponent_l83a034*>(self->actor->field_0x2b0);
    if (component) {
        const bool busy = on & (reinterpret_cast<UnkGunAmmo_l83a034*>(component)->field_0x688 != 0.0f);
        if (!(has_ammo | !busy))
            return;
    }

    if (on) {
        auto* ammo = reinterpret_cast<UnkGunAmmo_l83a034*>(component);
        if (ammo && self->use_alt && ammo->field_0x680 && ammo->field_0x680->field_0x10 &&
            (self->field_0x181 || ammo->field_0x691)) {
            fn_710083d27c(reinterpret_cast<UnkSamusGunComponent_b50*>(self), true);
            return;
        }
    }

    self->field_0x129 = !on;
    const bool has_flag = self->alt->field_0x1871 != 0;
    const bool usable = self->main->vtable->vf_0x30(self->main);
    if (!IsFree(self) || !self->main || has_flag != on || !self->alt || !usable)
        return;

    if (on) {
        self->ReleaseCurrent(self->alt, true);
        self->use_alt = false;
        UnkGunWeapon_l83a034* weapon = self->main;
        if (weapon && weapon->vtable->vf_0x1e0(weapon) <= 0.0f && self->main != self->secondary_data->data[0])
            fn_710083f7b0(reinterpret_cast<UnkSamusGunComponent_b50*>(self));
        self->SetCurrent(self->main, true, flag);
    } else {
        self->ReleaseCurrent(self->main, true);
        self->use_alt = true;
        self->SetCurrent(self->alt, true, flag);
    }
    self->vf_0x1a0(on);
}
