// UnkTU437 (the CAimComponent unit): drives the actor's aim animation actions and its facing angle, then
// keeps the aim state in step with what the movement object is doing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassAnalogAimTrack.h"
#include "reflected/CCharClassIgnoreRotationTrack.h"
#include "reflected/CCharClassIgnoreTurnTrack.h"
#include "reflected/CCharClassRelaxShotEndActionTrack.h"
#include "types.h"

using base::global::timeline::AllLayers;
using base::math::Vector3;

extern char g_unk_7101a23cd8[];

struct UnkAim_7100343ca8;
struct UnkMagnetState_l9aca44;
bool fn_71009aca44(UnkMagnetState_l9aca44* self, bool turn);
char* fn_71009a2c40(char* p0);

constexpr u64 kMainTrack_l34ff84 = 0xf4061ff25a2163d6;

struct UnkAimRecord_l34ff84 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkAimMovement_l34ff84 {
    u8 pad_0x0[0x58];
    f32 field_0x58;
    u8 pad_0x5c[0x3a8 - 0x5c];
    bool field_0x3a8;
    u8 pad_0x3a9[0x2d08 - 0x3a9];
    UnkAimRecord_l34ff84* record;  // 0x2d08

    bool IsIn(s32 kind) const { return record && record->kind == kind; }
    bool IsInEither(s32 a, s32 b) const { return record && (record->kind == a || record->kind == b); }
};
static_assert(__builtin_offsetof(UnkAimMovement_l34ff84, record) == 0x2d08, "layout");

struct UnkAimBody_l34ff84 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkAimActor_l34ff84;
struct UnkAimActorVtable_l34ff84 {
    void* pad_0x0[0x1b];
    void (*vf_0xd8)(UnkAimActor_l34ff84* self, const Vector3& angle, bool flag);
};

struct UnkAimActor_l34ff84 {
    UnkAimActorVtable_l34ff84* vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkAimBody_l34ff84* body;  // 0x1f0
    u8 pad_0x1f8[0x10];
    UnkAimMovement_l34ff84* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkAimActor_l34ff84, body) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkAimActor_l34ff84, animation) == 0x220, "layout");

struct UnkAim_l34ff84 {
    u8 pad_0x0[0x30];
    UnkAimActor_l34ff84* owner;  // 0x30
    u8 pad_0x38[0x2b8 - 0x38];
    f32 field_0x2b8;
    f32 field_0x2bc;

    // Whether the owner's movement object is in the state `kind`.
    bool IsMovementIn(s32 kind) const {
        UnkAimMovement_l34ff84* movement = owner->movement;
        return movement && movement->IsIn(kind);
    }
    bool IsMovementInEither(s32 a, s32 b) const {
        UnkAimMovement_l34ff84* movement = owner->movement;
        return movement && movement->IsInEither(a, b);
    }
};
static_assert(__builtin_offsetof(UnkAim_l34ff84, field_0x2b8) == 0x2b8, "layout");

// The slots of the id table this function reads.
struct UnkIdTable_l34ff84 {
    u8 pad_0x0[0xcc0];
    base::global::CStrId field_0xcc0;
    base::global::CStrId field_0xcc8;
    u8 pad_0xcd0[0xfd0 - 0xcd0];
    base::global::CStrId field_0xfd0;
    u8 pad_0xfd8[0x8];
    base::global::CStrId field_0xfe0;
    u8 pad_0xfe8[0x1328 - 0xfe8];
    base::global::CStrId field_0x1328;
    u8 pad_0x1330[0x1d98 - 0x1330];
    base::global::CStrId field_0x1d98;
    u8 pad_0x1da0[0x8];
    base::global::CStrId field_0x1da8;
};

static inline const UnkIdTable_l34ff84& IdTable() {
    return reinterpret_cast<const UnkIdTable_l34ff84&>(GameManagerIdTable());
}

// The ids of the end-of-aim actions: state 3 has its own, and so has the crouch (fn_71009e84e4).
static inline const base::global::CStrId& CrouchId() { return IdTable().field_0xcc0; }
static inline const base::global::CStrId& CrouchStateId() { return IdTable().field_0xcc8; }
static inline const base::global::CStrId& StandId() { return IdTable().field_0x1d98; }
static inline const base::global::CStrId& StandStateId() { return IdTable().field_0x1da8; }

struct UnkReqBase_l34ff84 {
    void* vtable;
    UnkReqBase_l34ff84() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkReqSpeed_l34ff84 {
    f32 x;
    f32 y;
};

// The parameters of a movement state (the vtable names the state).
struct UnkRequest_l34ff84 : UnkReqBase_l34ff84 {
    ActionInsertRequest params;
    u32 mode;
    UnkReqSpeed_l34ff84 speed;
    u32 field_0x44;

    UnkRequest_l34ff84(const ActionBlendTime& time, const AnimTimeRef& start, void* state_vtable)
        : params(time, start, AllLayers().bits) {
        mode = 3;
        speed = UnkReqSpeed_l34ff84();
        field_0x44 = 0;
        vtable = state_vtable;
    }
};

struct UnkAimTrack_l34ff84 {
    void** vtable;
    void Fill(ActionInsertRequest* request) {
        reinterpret_cast<void (*)(UnkAimTrack_l34ff84*, ActionInsertRequest*)>(vtable[3])(this, request);
    }
};

static inline f32 Sign(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

static inline void RequestState(UnkAimActor_l34ff84* owner, UnkRequest_l34ff84* request) {
    fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(owner->movement), request);
}

void fn_710034ff84(UnkDrainNotify_l7738c8* object, s32 state) {
    UnkAim_l34ff84* self = reinterpret_cast<UnkAim_l34ff84*>(object);
    fn_7100343eb4(reinterpret_cast<UnkAim_7100343ca8*>(self));

    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, CCharClassAnalogAimTrack::refl_GetClass())) {
        f32 angle_y = self->owner->transform.GetAngle().y;
        UnkAimBody_l34ff84* body = self->owner->body;
        UnkAimMovement_l34ff84* movement = self->owner->movement;

        bool turn = false;
        if ((angle_y > 1.5f && movement->field_0x58 < 0.0f) || (angle_y < -1.5f && movement->field_0x58 > 0.0f))
            turn = !fn_710117b348(animation, CCharClassIgnoreTurnTrack::refl_GetClass());

        if (*fn_7101177ae8(animation, kMainTrack_l34ff84) == IdTable().field_0xfe0 && self->field_0x2b8 > 1.5707964f &&
            Sign(movement->field_0x58) != Sign(self->field_0x2bc)) {
            UnkSendAction(animation, 0x0b7bc26004712b11, kMainTrack_l34ff84, 0x81, g_action_blend_time_zero,
                          g_anim_time_ref_from_playing_frames, AllLayers().bits);
        }

        bool sent = false;
        if (body && body->field_0xf9) {
            if (movement && movement->IsIn(0xd)) {
                sent = fn_71009aca44(reinterpret_cast<UnkMagnetState_l9aca44*>(movement->record), turn);
            } else {
                u64 id = IdTable().field_0xfd0.data->Key();
                UnkSendAction(animation, id, kMainTrack_l34ff84, 1, AllLayers().bits);
            }
        } else if (movement && fn_71009e12d0(movement)) {
            u64 id = IdTable().field_0x1328.data->Key();
            sent = UnkSendAction(animation, id, kMainTrack_l34ff84, 1, AllLayers().bits);
            fn_71009a2c40(reinterpret_cast<char*>(movement->record));
        } else if (turn) {
            u64 id = state == 3 ? 0x63d7ac071a7b589c : 0x1c9ba91cf1d90516;
            sent = UnkSendAction(animation, id, kMainTrack_l34ff84, 2, AllLayers().bits);
        } else {
            ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                        AllLayers().bits);
            if (movement && fn_71009e84e4(reinterpret_cast<char*>(movement))) {
                const base::global::CStrId& id = state == 3 ? CrouchStateId() : CrouchId();
                request.action = id.data->Key();
                request.insertFlags.bits = 1;
            } else {
                const base::global::CStrId& id = state == 3 ? StandStateId() : StandId();
                request.action = id.data->Key();
            }
            UnkTrackQuery query = {CCharClassRelaxShotEndActionTrack::refl_GetClass(), nullptr, -1.0f};
            fn_710117b08c(animation, &query);
            if (query.result)
                reinterpret_cast<UnkAimTrack_l34ff84*>(query.result)->Fill(&request);
            if (request.action != -1)
                CAnimationComponent_SendActionRequestRecordToTrack(
                    reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                    reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kMainTrack_l34ff84);
        }

        if (!fn_710117b348(animation, CCharClassIgnoreRotationTrack::refl_GetClass())) {
            UnkAimActor_l34ff84* owner = self->owner;
            Vector3 angle = sent ? owner->transform.GetAngle()
                                 : Vector3(0.0f, movement->field_0x58 > 0.0f ? 1.5707964f : -1.5707964f, 0.0f);
            owner->vtable->vf_0xd8(owner, angle, true);
        }
    }

    if (self->IsMovementIn(8)) {
        UnkAimMovement_l34ff84* movement = self->owner->movement;
        if (movement->field_0x3a8) {
            if (fn_71009e84e4(reinterpret_cast<char*>(movement))) {
                UnkRequest_l34ff84 request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                           g_unk_7101a23cd8 + 0x10);
                RequestState(self->owner, &request);
            } else {
                UnkRequest_l34ff84 request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                           &g_unk_7101a22d18[2]);
                RequestState(self->owner, &request);
            }
        } else {
            UnkRequest_l34ff84 request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                       g_unk_7101a22ce8 + 0x10);
            RequestState(self->owner, &request);
        }
    } else if (!self->IsMovementInEither(6, 0xd)) {
        fn_7100343ca8(reinterpret_cast<UnkAim_7100343ca8*>(self), false);
    }
}
