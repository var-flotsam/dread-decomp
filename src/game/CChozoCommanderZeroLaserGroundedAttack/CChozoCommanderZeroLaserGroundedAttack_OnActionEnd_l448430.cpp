// CChozoCommanderZeroLaserGroundedAttack's unit (661): when one of the attack's actions ends, moves the attack to its
// next state (+0x58) and plays that state's action, turning the owner toward its target first when it faces away.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;

struct UnkZeroLaserAction_l448430 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkZeroLaserTrack_l448430 {
    u8 pad_0x0[0x38];
    UnkZeroLaserAction_l448430* action;  // 0x38
};

struct UnkZeroLaserSource_l448430 {
    u8 pad_0x0[0x10];
    UnkZeroLaserTrack_l448430* track;  // 0x10
};

struct UnkZeroLaserEvent_l448430 {
    s32 kind;
    UnkZeroLaserSource_l448430* source;  // 0x8
};

struct UnkZeroLaserCurrent_l448430 {
    UnkZeroLaserAction_l448430* action;
};

// Knows the action that an actor is playing.
struct UnkZeroLaserPlayer_l448430 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkZeroLaserCurrent_l448430* GetCurrent(UnkActor* actor);
};

struct UnkZeroLaserTurnQuery_l448430 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    // Fills the query to turn the actor the way `dir` points.
    void Set(const CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

struct UnkZeroLaserAttack_l448430 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkZeroLaserPlayer_l448430* player;  // 0x50
    s32 state;                           // 0x58
    u8 pad_0x5c[0x8];
    base::math::Vector3 targetPos;  // 0x64
};

inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

bool fn_7100448430(UnkZeroLaserAttack_l448430* self, const UnkZeroLaserEvent_l448430* event) {
    void* anim = self->owner->field_0x220;
    if (!anim || event->kind != 1)
        return true;
    UnkZeroLaserTrack_l448430* track = event->source->track;
    UnkZeroLaserCurrent_l448430* current = self->player->GetCurrent(self->owner);
    if (track->action != current->action) {
        switch (track->action->id) {
        case 0xb5ce19a18ce52788ull:
            self->state = 3;
            UnkSendAction(anim, 0xf261f65c993c5792ull, 0xf4061ff25a2163d6ull, 1, base::global::timeline::AllLayers().bits);
            break;
        case 0x1d2e1272ac97bb00ull: {
            UnkActor* target = fn_7100d7c990(self->owner);
            self->targetPos = target ? base::math::Vector3(target->field_0x44, target->field_0x54, target->field_0x64)
                                     : self->targetPos;
            f32 targetX = self->targetPos.x;
            f32 dir = self->owner->field_0x44 <= targetX ? 1.0f : -1.0f;
            const base::math::Matrix44& place =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
            if (Sign(place.m[2]) != Sign(dir)) {
                self->state = 2;
                if (void* navigation = self->owner->field_0x298) {
                    UnkZeroLaserTurnQuery_l448430 query;
                    CVector3D way;
                    way.x = dir;
                    way.y = 0.0f;
                    way.z = 0.0f;
                    query.Set(way);
                    fn_71006f4b0c(navigation, &query, 0);
                    UnkSendAction(anim, 0x8a3a9268c0636610ull, 0xf4061ff25a2163d6ull, 1,
                                  base::global::timeline::AllLayers().bits);
                }
            } else {
                fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0xec3def3d82b1cd59ull, false);
                self->state = 1;
            }
            break;
        }
        case 0x8a3a9268c0636610ull:
            self->state = 1;
            UnkSendAction(anim, 0x5ffbe1b5c2fa0c1cull, 0xf4061ff25a2163d6ull, 1, base::global::timeline::AllLayers().bits);
            break;
        }
    } else {
        self->state = 1;
    }
    return true;
}
