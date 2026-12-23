// CSamusGunComponent unit: decides how the gun reacts to a shot's contact with an actor (state 0/2/6), applies
// a pending beam change and flags the contact. Names and layouts are placeholders.
#include <algorithm>
#include "game/CGunComponent.h"
#include "game/CLifeComponent.h"
#include "game/CSamusGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGunBeamInfo_ovb0070.h"
#include "game/UnkGunBeam_ovb0070.h"
#include "game/UnkTU2523.h"
#include "../../../src/game_s7/UnkIter.h"
#include "types.h"

struct UnkSamusGun_l85b3d0;
struct UnkActor_l85b3d0;
void fn_710085b3d0(UnkSamusGun_l85b3d0* self, UnkActor_l85b3d0* other, const s32* kind, void* contact);

struct UnkSamusGun_l85b110;
s32 fn_710085ab64(UnkSamusGun_l85b110* self, UnkActor* actor, void* contact);

struct UnkHitOwner_l85b110 {
    u8 pad_0x0[0x10];
    UnkActor* actor;
};

struct UnkHit_l85b110 {
    u8 pad_0x0[8];
    UnkHitOwner_l85b110* owner;  // 0x8
    u8 pad_0x10[0xc];
    u32 field_0x1c;
    u8 pad_0x20[0x94];
    u32 flags;  // 0xb4
};
static_assert(__builtin_offsetof(UnkHit_l85b110, flags) == 0xb4, "layout");

struct UnkHitAI_l85b110;
struct UnkHitAIVtable_l85b110 {
    u8 pad_0x0[0x688];
    void (*vf_0x688)(UnkHitAI_l85b110* self, void* contact, bool* blocked);
    void (*vf_0x690)(UnkHitAI_l85b110* self, void* contact, bool* blocked);
};
struct UnkHitAI_l85b110 {
    UnkHitAIVtable_l85b110* vtable;
};

struct UnkShotRef_l85b110 {
    u8 pad_0x0[0x10];
    UnkActor* actor;
};

struct UnkGunShot_l85b110 {
    UnkShotRef_l85b110* ref;
    u64 field_0x8;
    u32 field_0x10;

    UnkActor* GetActor() const { return ref ? ref->actor : nullptr; }
};

struct UnkSamusGun_l85b110 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x2f8];
    bool field_0x330;
    u8 pad_0x331[0xf];
    bool field_0x340;
    f32 field_0x344;
    UnkGunShot_l85b110* shots;
    u32 shot_count;
};
static_assert(__builtin_offsetof(UnkSamusGun_l85b110, shot_count) == 0x350, "layout");

// The actor as the shot list holds it, or the actor itself when no shot does.
static inline UnkActor* FindShotActor(UnkSamusGun_l85b110* self, UnkActor* actor) {
    for (u64 i = 0; i < self->shot_count; ++i) {
        UnkActor* held = self->shots[i].GetActor();
        if (held == actor)
            return held;
    }
    return actor;
}

// While the gun holds shots,the touched actor's AI may block the contact.
static inline bool IsBlocked(UnkSamusGun_l85b110* self, UnkActor* target, void* contact) {
    bool blocked = false;
    if (self->field_0x340) {
        if (auto* ai = static_cast<UnkHitAI_l85b110*>(target->field_0x240)) {
            bool seen = false;
            ai->vtable->vf_0x690(ai, contact, &seen);
            if (seen) {
                CLifeComponent* life = self->owner->field_0x1c0;
                blocked = life && fn_7101161088(life) && self->field_0x344 < 0.3f;
            }
            ai->vtable->vf_0x688(ai, contact, &blocked);
        }
    }
    return blocked;
}

// A pending beam change (+0x330) removes the owner's timeline that goes with the current beam.
static inline void ApplyBeamChange(UnkSamusGun_l85b110* self) {
    if (self->field_0x330) {
        self->field_0x330 = false;
        if (self->owner) {
            switch (fn_7100840828(reinterpret_cast<UnkSamusGun_ovb0070*>(self))->info->id) {
            case 0x6803e9b3d5c26ba0:
            case 0xb23e2ea9edd95fb7:
                fn_7100d7c94c(self->owner, &g_unk_710164ad48);
                break;
            case 0xa87817d815624dd3:
                fn_7100d7c94c(self->owner, &g_unk_710164ad50);
                break;
            case 0xa7b8a8ac9c26afaa:
                fn_7100d7c94c(self->owner, &g_unk_710164ad58);
                break;
            }
        }
    }
}

s32 fn_710085b110(UnkSamusGun_l85b110* self, UnkHit_l85b110* hit, void* contact) {
    s32 state = 0;
    if (!hit->owner)
        return state;
    UnkActor* actor = hit->owner->actor;
    if (!actor)
        return state;

    UnkActor* target = actor;
    if (self->field_0x340)
        target = FindShotActor(self, actor);
    if (IsBlocked(self, target, contact)) {
        state = 6;
    } else {
        state = hit->flags & 0x4000000 ? 2 : fn_710085ab64(self, actor, contact);
        if (state != 0 && state != 6) {
            if (self->field_0x340) {
                fn_710085b3d0(reinterpret_cast<UnkSamusGun_l85b3d0*>(self), reinterpret_cast<UnkActor_l85b3d0*>(actor), &state, contact);
                if (self->field_0x340)
                    state = 6;
                else
                    hit->flags |= 0x4000000;
            } else if (self->field_0x330) {
                fn_7100839b00(reinterpret_cast<char*>(self), false);
                ApplyBeamChange(self);
            }
        }
    }

    if (!self->field_0x330 && !self->field_0x340 && fn_7101161088(self->owner->field_0x1c0))
        hit->field_0x1c = 1;
    return state;
}
