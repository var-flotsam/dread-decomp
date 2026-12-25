// Unit 1437: picks the action a walker asks its animation for. The movement's own request comes first; without
// one a standing walker idles (or ends its last walk), and a moving one walks forward or backward by the side
// its velocity points to. `state` remembers which: 1 idle, 2 forward, 3 backward.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector3D;
using base::math::Matrix44;

ActionInsertRequest fn_71009766b8(UnkTrackMovement_ovb0021* self, bool forced);

// The request as this function copies it (ActionInsertRequest): the flag sets one by one after the rest.
struct UnkInsertFlags_l955950 {
    u32 bits;

    UnkInsertFlags_l955950& operator=(const UnkInsertFlags_l955950& other) {
        bits = other.bits;
        return *this;
    }
};

struct UnkRequest_l955950 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l955950 insertFlags;  // 0x24
    UnkInsertFlags_l955950 mask;         // 0x28
};
static_assert(sizeof(UnkRequest_l955950) == sizeof(ActionInsertRequest), "layout");

// The movement: its velocity and speed.
struct UnkMovement_l955950 {
    u8 pad_0x0[0x40];
    CVector3D velocity;  // 0x40
    u8 pad_0x4c[0x30];
    f32 speed;  // 0x7c
};
static_assert(__builtin_offsetof(UnkMovement_l955950, speed) == 0x7c, "layout");

// A track of a class based on CCharClassTweakActionBaseTrack.
struct UnkTweakTrack_l955950 : UnkTrackRecord_ovb0082 {
    u8 pad_0x8[0x2c];
    bool field_0x34;
};
static_assert(sizeof(UnkTweakTrack_l955950) == 0x38, "layout");

// The names of the actions.
struct UnkWalkNames_l955950 {
    u8 pad_0x0[0x8];
    CStrId idle;            // 0x8
    CStrId forward;         // 0x10
    CStrId backward;        // 0x18
    CStrId forward_start;   // 0x20
    CStrId backward_start;  // 0x28
    CStrId forward_end;     // 0x30
    CStrId backward_end;    // 0x38
};

struct UnkWalkActor_l955950;

struct UnkWalkSettings_l955950 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual const UnkWalkNames_l955950* vf_0x40(UnkWalkActor_l955950* actor);
};

struct UnkActorPart_l955950 {
    u8 pad_0x0[0x1610];
    void* field_0x1610;
};

struct UnkWalkActor_l955950 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a0];
    UnkMovement_l955950* movement;     // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkActorPart_l955950* field_0x240;
};
static_assert(__builtin_offsetof(UnkWalkActor_l955950, field_0x240) == 0x240, "layout");

struct UnkWalker_l955950 {
    u8 pad_0x0[0x30];
    UnkWalkActor_l955950* actor;  // 0x30
    u8 pad_0x38[0x8];
    UnkWalkSettings_l955950* settings;  // 0x40
};

// The entry of a track: the name of the action it plays.
struct UnkTrackEntry_l955950 {
    u8 pad_0x0[0x38];
    CStrId action;  // 0x38
};

static inline UnkTrackMovement_ovb0021* TrackMovement(UnkMovement_l955950* movement) {
    return reinterpret_cast<UnkTrackMovement_ovb0021*>(movement);
}

// Fills the request with one the movement built.
static inline void SetRequest(UnkRequest_l955950* request, const ActionInsertRequest& built) {
    *request = reinterpret_cast<const UnkRequest_l955950&>(built);
}

// The pool's empty entry is formed from the pool's address as bytes: as a member Clang swaps the cmp operands.
static inline bool IsEmpty(const CStrId& id) {
    return id.data == reinterpret_cast<const StringPoolEntry*>(reinterpret_cast<const char*>(g_string_pool) + 0x10);
}

static inline bool HasAction(UnkAnimationComponent* animation, u64 key) {
    return fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(key)) != nullptr;
}

static inline bool IsPlaying(UnkAnimationComponent* animation, const CStrId& id) {
    return fn_710117ae38(animation, id.data->Key(), false);
}

static inline bool IsPlayingLike(UnkAnimationComponent* animation, const CStrId& id) {
    return CAnimationComponent_IsPlayingActionNameContaining(
        reinterpret_cast<UnkStruct_710117af10*>(animation),
        reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&id)), false);
}

// Has the track that tweaks the end of an action, when one plays, fill the request; else takes the action `end`.
static inline void RequestEnd(UnkWalker_l955950* self, UnkRequest_l955950* request, const CStrId& end) {
    if (UnkAnimationComponent* animation = self->actor->animation) {
        UnkTrackQuery query = {fn_7100c55bc8(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (query.result) {
            reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(
                    reinterpret_cast<ActionInsertRequest*>(request));
            return;
        }
    }
    request->action = end.data->Key();
}

// The end of the walk the walker was in; false when it was in none or that has no end action.
static inline bool RequestWalkEnd(UnkWalker_l955950* self, UnkAnimationComponent* animation,
                                  const UnkWalkNames_l955950* names, const s32* state, UnkRequest_l955950* request) {
    if (*state == 1)
        return false;
    if (*state == 2 && !IsEmpty(names->forward_end) && HasAction(animation, names->forward_end.data->Key())) {
        RequestEnd(self, request, names->forward_end);
        return true;
    }
    if (*state == 3 && !IsEmpty(names->backward_end) && HasAction(animation, names->backward_end.data->Key())) {
        RequestEnd(self, request, names->backward_end);
        return true;
    }
    return false;
}

// The request of a walker whose movement built none: by its speed and the side it moves to.
static inline void PickWalk(UnkWalker_l955950* self, UnkMovement_l955950* movement, UnkAnimationComponent* animation,
                            UnkActorPart_l955950* part, void* part_data, const UnkWalkNames_l955950* names, s32* state,
                            UnkRequest_l955950* request, bool keep) {
    if (!animation || !part || !part_data)
        return;
    if (movement->speed == 0.0f) {
        SetRequest(request, fn_71009767f4(TrackMovement(movement), true));
        if (request->action == -1 && !RequestWalkEnd(self, animation, names, state, request)) {
            if ((!IsEmpty(names->forward_end) && IsPlayingLike(animation, names->forward_end)) ||
                (!IsEmpty(names->backward_end) && IsPlayingLike(animation, names->backward_end))) {
                // An end action still plays: goes on with it.
                const UnkTrackEntry_l955950* entry = static_cast<const UnkTrackEntry_l955950*>(
                    fn_7101177d2c(animation, 0xf4061ff25a2163d6));
                request->action = entry->action.data->Key();
            } else {
                request->action = names->idle.data->Key();
            }
        }
        *state = 1;
    } else {
        CVector3D velocity = movement->velocity;
        const Matrix44& transform = fn_710002614c(&self->actor->transform);
        CVector3D forward = {transform.m[2], transform.m[6], transform.m[10]};
        f32 facing = velocity.x * forward.x + velocity.y * forward.y + velocity.z * forward.z;
        if (facing >= 0.0f) {
            SetRequest(request, fn_7100976944(TrackMovement(movement), true));
            if (request->action == -1) {
                UnkTrackQuery query = {fn_7100c59098(), nullptr, -1.0f};
                fn_710117b08c(animation, &query);
                if (query.result && !keep) {
                    reinterpret_cast<UnkTweakTrack_l955950*>(query.result)->vf_0x18(
                    reinterpret_cast<ActionInsertRequest*>(request));
                    if (!reinterpret_cast<UnkTweakTrack_l955950*>(query.result)->field_0x34)
                        request->insertFlags.bits |= 0x8000;
                } else if ((*state != 2 && !IsEmpty(names->forward_start) &&
                            HasAction(animation, names->forward_start.data->Key()) &&
                            !IsPlaying(animation, names->forward)) ||
                           (!IsEmpty(names->forward_start) && IsPlaying(animation, names->forward_start))) {
                    request->action = names->forward_start.data->Key();
                } else {
                    request->action = names->forward.data->Key();
                }
            }
            *state = 2;
        } else {
            UnkTrackQuery query = {fn_7100c56928(), nullptr, -1.0f};
            fn_710117b08c(animation, &query);
            if (query.result && !keep) {
                reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(
                    reinterpret_cast<ActionInsertRequest*>(request));
            } else if ((*state != 3 && !IsEmpty(names->backward_start) &&
                        HasAction(animation, names->backward_start.data->Key()) &&
                        !IsPlaying(animation, names->forward)) ||
                       (!IsEmpty(names->backward_start) && IsPlaying(animation, names->backward_start))) {
                request->action = names->backward_start.data->Key();
            } else {
                request->action = names->backward.data->Key();
            }
            *state = 3;
        }
    }
}

void fn_7100955950(UnkWalker_l955950* self, s32* state, UnkRequest_l955950* request, bool keep) {
    UnkWalkActor_l955950* actor = self->actor;
    if (!actor)
        return;
    UnkMovement_l955950* movement = actor->movement;
    if (!movement)
        return;
    UnkAnimationComponent* animation = actor->animation;
    UnkActorPart_l955950* part = actor->field_0x240;
    void* part_data = part ? part->field_0x1610 : nullptr;
    const UnkWalkNames_l955950* names = self->settings->vf_0x40(actor);

    SetRequest(request, fn_71009766b8(TrackMovement(movement), false));
    if (request->action == -1)
        PickWalk(self, movement, animation, part, part_data, names, state, request, keep);

    // Falls back on idling when there is no action, or none the animation knows.
    if (request->action == -1 || !HasAction(animation, request->action))
        request->action = names->idle.data->Key();
}
