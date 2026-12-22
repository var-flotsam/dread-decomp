// CSamusMovementState::CParams's unit (tools/tu_map.py), two functions that share the unit's sound statics.
// fn_71009b0f24: while the movement has a pending morph-ball transition, lets the state fill a transition and hands
// it to the movement; when the transition asks for it, notifies the game manager and plays the to-morph-ball sound.
// The pending flag is cleared either way.
// fn_71009b1e14: starts a jump: picks the collision the movement takes (its own, or the owner's named one), plays the
// jump whoosh in the owner's mode 2, then hands the collision to the movement. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTU2523.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkMove_b152;
bool fn_71009e7f20(UnkMove_b152* self);
bool fn_71009e8218(UnkMove_b152* self, const UnkRequest_7101176ea8* request, bool flag);

struct UnkEntityWithSound;

struct UnkMorphDesc_l9b0f24 {
    u64 words[2];
};

struct UnkMorphBlend_l9b0f24 {
    u64 kind;
    u32 value;
};

// A movement transition: an id (-1 for none), the two descriptors of UnkSpitSend.h, flags, a mask and
// whether the change into the morph ball is to be announced.
struct UnkMorphRequest_l9b0f24 {
    s64 id;
    u64 desc[2];      // 0x8
    u64 blend_kind;   // 0x18
    u32 blend_value;  // 0x20
    u32 flags;        // 0x24
    u32 mask;         // 0x28
    u8 pad_0x2c[4];
    bool announce;    // 0x30
};

struct UnkMorphMovement_l9b0f24 {
    u8 pad_0x0[0x51a4];
    bool pending;  // 0x51a4
};

struct UnkMorphState_l9b0f24 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkEntityWithSound* owner;           // 0x30
    UnkMorphMovement_l9b0f24* movement;  // 0x38

    bool vf_0x120(UnkMorphRequest_l9b0f24* request) {
        return reinterpret_cast<bool (*)(UnkMorphState_l9b0f24*, UnkMorphRequest_l9b0f24*)>(vtable[0x120 / 8])(
            this, request);
    }
    void vf_0x128() { reinterpret_cast<void (*)(UnkMorphState_l9b0f24*)>(vtable[0x128 / 8])(this); }
};

void fn_71009b0f24(UnkMorphState_l9b0f24* self) {
    if (fn_71009e7f20(reinterpret_cast<UnkMove_b152*>(self->movement)) && self->movement->pending) {
        const UnkMorphDesc_l9b0f24* desc = reinterpret_cast<const UnkMorphDesc_l9b0f24*>(&g_action_blend_time_default);
        u64 desc0 = desc->words[0];
        u64 desc1 = desc->words[1];
        const UnkMorphBlend_l9b0f24* blend = reinterpret_cast<const UnkMorphBlend_l9b0f24*>(&g_anim_time_ref_start);
        u64 kind = blend->kind;
        u32 value = blend->value;
        u32 mask = base::global::timeline::AllLayers().bits;
        UnkMorphRequest_l9b0f24 request;
        request.id = -1;
        request.desc[0] = desc0;
        request.desc[1] = desc1;
        request.blend_kind = kind;
        request.blend_value = value;
        request.flags = 0;
        request.mask = mask;
        request.announce = false;
        if (self->vf_0x120(&request)) {
            fn_71009e8218(reinterpret_cast<UnkMove_b152*>(self->movement),
                          reinterpret_cast<const UnkRequest_7101176ea8*>(&request), true);
            self->vf_0x128();
            if (request.announce) {
                fn_7100df3418(g_unk_7101d47310, true, false, nullptr);
                static CFilePathStrId s_sound("actors/samus/samus_to_mb_03.wav", true);
                static UnkSoundDesc s_desc;
                s_desc.kind.field_0x0 = 0;
                s_desc.path = s_sound;
                s_desc.field_0x6d = true;
                s_desc.field_0x38 = 0.4f;
                s_desc.field_0x3c = 500.0f;
                s_desc.field_0x40 = 3000.0f;
                s_desc.field_0x44 = 1.3f;
                fn_7100d7c374(self->owner, &s_desc, &g_empty_str_id, false, true, true);
            }
        }
    }
    self->movement->pending = false;
}

extern "C" int rand();

__attribute__((visibility("hidden"))) extern u64 g_unk_717273caf0;

struct UnkJumpModeInfo_l9b1e14 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
};

struct UnkJumpModeHolder_l9b1e14 {
    u8 pad_0x0[0x50];
    UnkJumpModeInfo_l9b1e14* info;  // 0x50
};

struct UnkJumpOwner_l9b1e14 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[8];
    UnkJumpModeHolder_l9b1e14* mode;  // 0x2b0
};

struct UnkJumpMovement_l9b1e14 {
    void** vtable;
    u8 pad_0x8[0x3a0];
    bool field_0x3a8;  // 0x3a8

    UnkCollisionObject* vf_0x2a8() {
        return reinterpret_cast<UnkCollisionObject* (*)(UnkJumpMovement_l9b1e14*)>(vtable[0x2a8 / 8])(this);
    }
    void vf_0x2b0(UnkCollisionObject* collision) {
        reinterpret_cast<void (*)(UnkJumpMovement_l9b1e14*, UnkCollisionObject*)>(vtable[0x2b0 / 8])(this,
                                                                                                collision);
    }
};
static_assert(__builtin_offsetof(UnkJumpMovement_l9b1e14, field_0x3a8) == 0x3a8, "layout");

bool fn_71009ecd58(UnkJumpMovement_l9b1e14* movement);

struct UnkJumpState_l9b1e14 {
    u8 pad_0x0[0x30];
    UnkJumpOwner_l9b1e14* owner;        // 0x30
    UnkJumpMovement_l9b1e14* movement;  // 0x38
};

// Whether the owner's animation plays the converting-to-morph-ball track.
static inline bool IsConvertingToMorphBall(UnkJumpOwner_l9b1e14* owner) {
    if (owner) {
        UnkAnimationComponent* animation = owner->animation;
        if (animation)
            return fn_710117b348(animation, fn_7100cf2ae8());
    }
    return false;
}

void fn_71009b1e14(UnkJumpState_l9b1e14* self) {
    bool converting = IsConvertingToMorphBall(self->owner);
    UnkJumpMovement_l9b1e14* movement = self->movement;
    UnkCollisionObject* collision;
    if (movement->field_0x3a8 || converting || fn_71009ecd58(movement)) {
        collision = self->movement->vf_0x2a8();
        UnkJumpModeHolder_l9b1e14* mode = self->owner->mode;
        if (mode && mode->info && mode->info->mode == 2) {
            static CFilePathStrId s_whoosh1("actors/samus/samus_jumpwhoosh_01.wav", true);
            static CFilePathStrId s_whoosh2("actors/samus/samus_jumpwhoosh_02.wav", true);
            static UnkSoundDesc s_desc;
            s_desc.kind.field_0x0 = 0;
            // Both choices name the first whoosh in the original.
            s_desc.path = (rand() & 1) ? s_whoosh1 : s_whoosh1;
            s_desc.field_0x6d = true;
            s_desc.field_0x38 = 0.0f;
            s_desc.field_0x3c = 500.0f;
            s_desc.field_0x40 = 3000.0f;
            s_desc.field_0x44 = 1.3f;
            fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->owner), &s_desc, &CStrId::Empty(), false, true,
                          true);
        }
    } else {
        collision = fn_71008640a4(self->owner->collision, reinterpret_cast<CStrId*>(&g_unk_717273caf0));
    }
    self->movement->vf_0x2b0(collision);
}
