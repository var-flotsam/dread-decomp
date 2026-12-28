// CHecathonAIComponent's unit (tools/tu_map.py unit 865): while armed (+0x147cd), tests whether the player's
// movement body touches `shape`; on a touch, unless the player is speed-boosting or shinesparking (state 6),
// sends the player's life component a damage request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e91a0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e9198;

struct UnkAbility;
struct UnkAbilitySet;
struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;
struct UnkLavaDropsShape_A2_b71;

struct UnkHecathonTunable_l5ab53c {
    u8 pad_0x0[0x44];
    f32 field_0x44;
};

struct UnkHecathonDamageTunable_l5ab53c {
    u8 pad_0x0[0x250];
    f32 field_0x250;
    u8 pad_0x254[0x58];
    f32 field_0x2ac;
};

// The identity transform the touch test is made with.
struct UnkTransform_l5ab53c {
    f32 m[16];

    UnkTransform_l5ab53c() {
        for (s32 i = 0; i < 16; i++)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
    }
};

struct UnkHecathonDamage_l5ab53c {
    void* vtable;
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x11];
    bool field_0x21;
    u8 pad_0x22[0x7];
    bool field_0x29;
    u8 pad_0x2a[0x2];
    f32 field_0x2c;
    u8 pad_0x30[0x84];
    u32 field_0xb4;
    u8 damage_id[0x8];  // 0xb8: a CStrId, released by the destructor
    u8 pad_0xc0[0x40];

    UnkHecathonDamage_l5ab53c() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkHecathonDamage_l5ab53c() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
    CStrId& DamageId() { return *reinterpret_cast<CStrId*>(damage_id); }
};
static_assert(sizeof(UnkHecathonDamage_l5ab53c) == 0x100, "UnkHecathonDamage_l5ab53c layout");
static_assert(__builtin_offsetof(UnkHecathonDamage_l5ab53c, field_0xb4) == 0xb4, "layout");

struct UnkHecathonLife_l5ab53c {
    void** vtable;

    void vf_0x188(UnkHecathonDamage_l5ab53c* request) {
        reinterpret_cast<void (*)(UnkHecathonLife_l5ab53c*, UnkHecathonDamage_l5ab53c*)>(vtable[0x188 / 8])(this,
                                                                                                        request);
    }
};

struct UnkHecathonAbilityState_l5ab53c {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkHecathonAbility_l5ab53c {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x18];
    UnkHecathonAbilityState_l5ab53c* sub;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4

    s32 GetState() const {
        if (state == 7)
            return sub ? sub->state : 7;
        return state;
    }
};

struct UnkHecathonMode_l5ab53c {
    u8 pad_0x0[0x50c];
    u32 field_0x50c;
};

struct UnkHecathonAI_l5ab53c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146d0 - 0x38];
    UnkHecathonMode_l5ab53c* mode;  // 0x146d0
    u8 pad_0x146d8[0x1477c - 0x146d8];
    f32 field_0x1477c;
    u8 pad_0x14780[0x14794 - 0x14780];
    bool touching;  // 0x14794
    u8 pad_0x14795[0x147cd - 0x14795];
    bool armed;  // 0x147cd
};

template <const CClass* (*GetClass)()>
static inline UnkHecathonAbility_l5ab53c* FindAbility(UnkAbilitySet* abilities, const base::global::CStrId& id) {
    auto* ability = reinterpret_cast<UnkHecathonAbility_l5ab53c*>(fn_71003012f8(abilities, id));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->vf_0x0(), GetClass()) ? ability : nullptr;
}

static inline bool InState6(UnkHecathonAbility_l5ab53c* ability) {
    return ability && ability->GetState() == 6;
}

// True while the player is speed-boosting or shinesparking (either ability in state 6).
static inline bool IsBoosting(UnkActor* player) {
    auto* abilities = static_cast<UnkAbilitySet*>(player->field_0x2e0);
    if (!abilities)
        return false;
    UnkHecathonAbility_l5ab53c* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    UnkHecathonAbility_l5ab53c* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    return InState6(boost) || InState6(spark);
}

void fn_71005ab53c(UnkHecathonAI_l5ab53c* self, UnkLavaDropsShape_A2_b71* shape) {
    if (!self->armed)
        return;
    void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200);
    if (!body)
        return;
    bool touching;
    {
        UnkTransform_l5ab53c transform;
        touching = fn_7100d57ca0(shape, &transform, body, nullptr, 0);
    }
    if (touching) {
        UnkActor* player = fn_7100d7c990(self->owner);
        if (player && !IsBoosting(player)) {
            self->field_0x1477c = reinterpret_cast<const UnkHecathonTunable_l5ab53c*>(&g_tunable_char_class_hecatho_ai_component)->field_0x44;
            UnkHecathonDamage_l5ab53c request;
            const auto* tunable = reinterpret_cast<const UnkHecathonDamageTunable_l5ab53c*>(&g_tunable_char_class_attack_component);
            f32 damage;
            if (self->mode->field_0x50c) {
                request.DamageId() = g_unk_71726e91a0;
                damage = tunable->field_0x2ac;
            } else {
                request.DamageId() = g_unk_71726e9198;
                damage = tunable->field_0x250;
            }
            fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), damage);
            request.field_0xb4 = 0x10000000;
            request.field_0x21 = true;
            request.field_0x29 = true;
            request.field_0x2c = self->field_0x1477c;
            AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
            fn_710116a168(player->field_0x1c0, self->owner->field_0x30);
            reinterpret_cast<UnkHecathonLife_l5ab53c*>(player->field_0x1c0)->vf_0x188(&request);
            self->armed = false;
        }
    } else if (self->touching) {
        if (UnkActor* player = fn_7100d7c990(self->owner))
            fn_710116a170(player->field_0x1c0, self->owner->field_0x30);
    }
    self->touching = touching;
}
