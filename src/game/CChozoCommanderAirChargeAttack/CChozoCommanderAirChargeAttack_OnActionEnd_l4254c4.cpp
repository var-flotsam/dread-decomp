// CChozoCommanderAirChargeAttack's unit (643): when the air charge's action (0x407fa97ab1c276fb) ends, plays the
// follow-up action, turning the owner toward the side the target will be on when it faces away, then unhooks the
// callback link (+0x68, handle +0x80).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMatrix44Words.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU54.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;

struct UnkAirChargeAction_l4254c4 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkAirChargeTrack_l4254c4 {
    u8 pad_0x0[0x38];
    UnkAirChargeAction_l4254c4* action;  // 0x38
};

struct UnkAirChargeSource_l4254c4 {
    u8 pad_0x0[0x10];
    UnkAirChargeTrack_l4254c4* track;  // 0x10
};

struct UnkAirChargeEvent_l4254c4 {
    s32 kind;
    UnkAirChargeSource_l4254c4* source;  // 0x8
};

struct UnkTurnQuery_l4254c4 {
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

struct UnkAirChargeAttack_l4254c4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x4c];
    base::math::Vector3 offset;  // 0x5c
    u8 link[0x18];               // 0x68
    WeakHandle* handle;          // 0x80
};

inline const base::math::Matrix44* Transform(UnkActor* actor) {
    return reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38);
}

// Transforms `v` by the matrix `m`.
inline base::math::Vector3 Apply(const UnkMatrix44Words& m, const base::math::Vector3* v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), v);
}

inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

bool fn_71004254c4(UnkAirChargeAttack_l4254c4* self, const UnkAirChargeEvent_l4254c4* event) {
    if (event->kind != 1 || event->source->track->action->id != 0x407fa97ab1c276fbull)
        return true;
    void* anim = self->owner->field_0x220;
    void* ai = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (anim && ai && target) {
        f32 aimX = target->field_0x44;
        {
            UnkKraidCreatureVec velocity = fn_7100d7be08(target);
            aimX += velocity.x * 0.2f;
        }
        base::math::Vector3 offset = Apply(
            CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&fn_710002614c(Transform(self->owner)))),
            &self->offset);
        const base::math::Matrix44* place = Transform(self->owner);
        f32 dir = aimX >= self->owner->field_0x44 + offset.x ? 1.0f : -1.0f;
        bool facing = Sign(dir) == Sign(fn_710002614c(place).m[2]);
        if (facing) {
            UnkSendAction(anim, 0xe3779ee8dacd6c46ull, 0xf4061ff25a2163d6ull, 0, base::global::timeline::AllLayers().bits);
        } else {
            UnkSendAction(anim, 0xe750d60faa7f5712ull, 0xf4061ff25a2163d6ull, 0, base::global::timeline::AllLayers().bits);
            UnkTurnQuery_l4254c4 query;
            CVector3D way;
            way.x = dir;
            way.y = 0.0f;
            way.z = 0.0f;
            query.Set(way);
            fn_71006f4b0c(ai, &query, 0);
        }
    }
    if (WeakHandle* handle = self->handle) {
        if (UnkWeakTarget* track = handle->target)
            fn_710117b3f0(track, self->link);
        ResetRef(&self->handle);
    }
    return true;
}
