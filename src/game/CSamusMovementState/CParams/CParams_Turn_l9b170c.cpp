// CSamusMovementState::CParams unit: checks the actor's turn: outside a turn track, a facing near the
// vertical against the movement asks for the default action; inside one, a turn against the motion
// plays the tweak-turn action request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CSamusMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "types.h"

const base::reflection::CClass* fn_7100cfabc8();  // CCharClassForceDefaultActionTrack::refl_GetClass

// The force-default track, as far as this reads it.
struct UnkForceDefaultTrack_l9b170c {
    u8 pad_0x0[0x18];
    bool force;      // 0x18
    bool force_alt;  // 0x19
};

// The tweak-turn track that fills the request in.
struct UnkTurnTrack_l9b170c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

struct UnkTurnActor_l9b170c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkTurnActor_l9b170c, animation) == 0x220, "layout");

struct UnkTurnMovement_l9b170c {
    u8 pad_0x0[0x58];
    f32 speed;  // 0x58
    u8 pad_0x5c[0x6e8 - 0x5c];
    f32 turn;  // 0x6e8
};

struct UnkTurnState_l9b170c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkTurnActor_l9b170c* actor;        // 0x30
    UnkTurnMovement_l9b170c* movement;  // 0x38
    u8 pad_0x40[0x159 - 0x40];
    bool turning;  // 0x159

    bool vf_0x138() { return reinterpret_cast<bool (*)(UnkTurnState_l9b170c*)>(vtable[0x138 / 8])(this); }
    void vf_0x140(bool force) {
        reinterpret_cast<void (*)(UnkTurnState_l9b170c*, bool)>(vtable[0x140 / 8])(this, force);
    }
    void vf_0x150(ActionInsertRequest* request) {
        reinterpret_cast<void (*)(UnkTurnState_l9b170c*, ActionInsertRequest*)>(vtable[0x150 / 8])(this, request);
    }
};

// Whether the facing is near the vertical on the side the actor moves away from.
static inline bool FacesAgainstMovement(f32 yaw, f32 speed) {
    return (yaw > 1.5f && yaw < 1.6415927f && speed < 0.0f) ||
           (yaw < -1.5f && yaw > -1.6415927f && speed > 0.0f);
}

void fn_71009b170c(UnkStandState_ovb0103* state) {
    UnkTurnState_l9b170c* self = reinterpret_cast<UnkTurnState_l9b170c*>(state);
    if (!self->vf_0x138())
        return;
    if (fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement)))
        return;

    f32 turn = self->movement->turn;
    if (!fn_710117b348(self->actor->animation, fn_7100d2b3a8())) {
        const base::math::Vector3 facing = self->actor->xform.GetAngle();
        const f32 speed = self->movement->speed;
        if (FacesAgainstMovement(facing.y, speed)) {
            UnkTrackQuery query = {fn_7100cfabc8(), nullptr, -1.0f};
            bool force = false;
            if (self->actor->animation) {
                fn_710117b08c(self->actor->animation, &query);
                if (query.result) {
                    UnkForceDefaultTrack_l9b170c* track =
                        reinterpret_cast<UnkForceDefaultTrack_l9b170c*>(query.result);
                    force = track->force || track->force_alt;
                }
            }
            self->vf_0x140(force);
        }
        return;
    }

    if (turn + 1e-5f >= 0.0f && turn - 1e-5f <= 0.0f)
        return;

    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    fn_7101179d08(self->actor->animation, &motion, &g_unk_717270ec68);
    base::math::Matrix44 moved = fn_71000127c8(self->actor->xform.GetMatrix(), motion.xform.GetMatrix());
    f32 hint = self->actor->xform.GetAngle().z;
    base::math::Vector3 angle = fn_7100079b18(reinterpret_cast<Transform*>(&moved), hint);
    bool against = turn * angle.y < 0.0f;
    self->turning = against;
    if (!against)
        return;

    UnkTrackQuery query = {fn_7100d34868(), nullptr, -1.0f};
    if (!self->actor->animation)
        return;
    fn_710117b08c(self->actor->animation, &query);
    if (!query.result)
        return;
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    reinterpret_cast<UnkTurnTrack_l9b170c*>(query.result)->vf_0x18(&request);
    if (request.action == -1)
        return;
    request.insertFlags.bits |= 1;
    if (CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->actor->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6)) {
        self->turning = false;
        self->vf_0x150(&request);
    }
}
