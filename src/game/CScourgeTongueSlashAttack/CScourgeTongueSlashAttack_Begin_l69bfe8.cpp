// CScourgeTongueSlashAttack's unit (tools/tu_map.py unit 1031): starts the attack. When the flat distance check
// holds it plays the slash track and keeps the aim; otherwise it picks a turn track from the AI's target point
// and the movement's side, and asks the actor's +0x298 to face away.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::UnkReflTypeIdArg;

struct UnkScourgeQuery;
bool CScourgeTongueSlashAttack_CheckWithFlatDistanceToTarget(UnkScourgeQuery* query, bool, u32* outIndex, f32* outValue);
struct UnkScourgeAI_sca;
bool fn_71006a07e0(UnkScourgeAI_sca* self);
struct CScourgeAIComponent;
bool fn_71006a0884(CScourgeAIComponent* self);
bool fn_71006a1238(void* state, UnkActor* actor, bool* moving, Vector3* pos, bool* mode);

struct UnkScourgeSlashAttack_l69bfe8 {
    void** vtable;
    UnkActor* actor;
    u8 pad_0x10[0x24];
    u32 state;  // 0x34
    u8 pad_0x38[0x2c];
    f32 angle;     // 0x64
    f32 distance;  // 0x68
};

struct UnkScourgeAI_l69bfe8 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x48];
    CVector2D point;  // 0x50
    u8 pad_0x58[0x10];
    u8 follower[0x14750 - 0x68];  // 0x68
    u8 field_0x14750[8];
};

struct UnkScourgeMoveState_l69bfe8 {
    u8 pad_0x0[0x8c];
    f32 x;  // 0x8c
    f32 y;  // 0x90
};

struct UnkScourgeMovement_l69bfe8 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkScourgeMoveState_l69bfe8 state;  // 0x8e8
    u8 pad_0x97c[0x1c08 - 0x97c];
    bool side;  // 0x1c08
};

// The block handed to the actor's +0x298 to face a direction.
struct UnkScourgeFace_l69bfe8 {
    void** vtable;
    CVector3D dir;  // 0x8
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkScourgeFace_l69bfe8() {
        vtable = g_unk_7101a24b58 + 2;
        dir = CVector3D{0.0f, 0.0f, 0.0f};
        field_0x14 = 0;
        field_0x1c = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

inline bool PlayTrack_l69bfe8(void* animation, u64 track, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, track, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                                 &g_anim_time_ref_start, mask);
}

inline const Matrix44& Transform_l69bfe8(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const Matrix44*>(actor->field_0x38));
}

inline UnkScourgeMoveState_l69bfe8* MoveState_l69bfe8(UnkScourgeMovement_l69bfe8* movement) {
    UnkScourgeMoveState_l69bfe8* state = &movement->state;
    return fn_71010cc3a4(movement) == 1 ? state : nullptr;
}

// Puts a position on the movement's state point, on the ground, when it has one.
inline void Ground_l69bfe8(CVector3D* pos, UnkScourgeMovement_l69bfe8* movement) {
    if (fn_71010cc3a4(movement) == 1) {
        const UnkScourgeMoveState_l69bfe8* state = MoveState_l69bfe8(movement);
        pos->z = 0.0f;
        pos->x = state->x;
        pos->y = state->y;
    }
}

inline CVector3D MakeVector_l69bfe8(f32 x, f32 y, f32 z) {
    return {x, y, z};
}

inline bool Near_l69bfe8(f32 center, f32 v) {
    return center - 5.0f <= v && center + 5.0f >= v;
}

inline bool Within_l69bfe8(const CVector3D& a, const CVector3D& b) {
    return Near_l69bfe8(a.x, b.x) && Near_l69bfe8(a.y, b.y) && Near_l69bfe8(a.z, b.z);
}

struct UnkScourgeSlash_l69bc90;

void fn_710069bfe8(UnkScourgeSlash_l69bc90* attack) {
    UnkScourgeSlashAttack_l69bfe8* self = reinterpret_cast<UnkScourgeSlashAttack_l69bfe8*>(attack);
    UnkScourgeAI_l69bfe8* ai = static_cast<UnkScourgeAI_l69bfe8*>(self->actor->field_0x240);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710069ef44()))
        ai = nullptr;
    UnkActor* actor = self->actor;
    void* animation = actor->field_0x220;
    UnkScourgeMovement_l69bfe8* movement = static_cast<UnkScourgeMovement_l69bfe8*>(actor->field_0x218);
    void* facer = actor->field_0x298;

    f32 angle = 0.0f;
    f32 distance = -1.0f;
    if (!CScourgeTongueSlashAttack_CheckWithFlatDistanceToTarget(reinterpret_cast<UnkScourgeQuery*>(self), true,
                                                                 reinterpret_cast<u32*>(&angle), &distance))
        // A jump, so that the request below is declared past it (see there).
        goto pick_turn;

    // Declared past a jump, as the turn's below (no lifetime markers): each request keeps its own stack slot.
    UnkReflTypeIdArg slash_mode, slash_mask;
    if (animation && PlayTrack_l69bfe8(animation, 0x9126a66214e9f4e6, &slash_mode, &slash_mask)) {
        self->angle = angle;
        self->distance = distance;
        self->state = 1;
        return;
    }
    // The shared exit: the attack ends here, and no request was declared on the way.
    goto fail;

pick_turn:
    if (!ai || !animation || !movement)
        // The shared exit, past the turn's request.
        goto fail;

    u64 track;
    bool turn;
    if (fn_71006a07e0(reinterpret_cast<UnkScourgeAI_sca*>(ai)) &&
        fn_71006a0884(reinterpret_cast<CScourgeAIComponent*>(ai))) {
        const Matrix44& m = Transform_l69bfe8(self->actor);
        CVector3D here = {m.m[3], m.m[7], m.m[11]};
        Ground_l69bfe8(&here, movement);
        track = 0x0e3f22fc261476ea;
        turn = false;
    } else {
        bool side = movement->side;
        bool found = true;
        CVector3D target = {ai->point.x, ai->point.y, 0.0f};
        if (!fn_71006a1238(ai->field_0x14750, self->actor, &found, reinterpret_cast<Vector3*>(&target), &side)) {
            track = ~0ull;
            turn = false;
        } else if (!found) {
            bool flag = movement->side;
            turn = side != flag;
            track = turn ? 0x311caad248c1ec9c : 0x8bd0e355257db062;
        } else {
            UnkActor* owner = self->actor;
            CVector3D here = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
            Ground_l69bfe8(&here, movement);
            if (Within_l69bfe8(here, target)) {
                track = 0x0e3f22fc261476ea;
                turn = false;
            } else {
                bool flag = movement->side;
                CVector2D point = {0.0f, 0.0f};
                bool forward;  // unset in the original (the search sets it)
                bool blocked;  // unset in the original (the search sets it)
                s32 edge_from = -1;
                s32 edge_to = -1;
                f32 along = -1.0f;
                UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(ai->follower);
                UnkAIPathSearchOut out;
                CVector2D from;
                UnkActor* walker = self->actor;
                CVector3D pos = MakeVector_l69bfe8(walker->field_0x44, walker->field_0x54, walker->field_0x64);
                fn_710007b430(&from, &pos);
                CVector2D dir;
                fn_710007b430(&dir, &movement->dir);
                CVector2D facing;
                const Matrix44& m = Transform_l69bfe8(self->actor);
                CVector3D axis = MakeVector_l69bfe8(m.m[2], m.m[6], m.m[10]);
                fn_710007b430(&facing, &axis);
                bool ok = fn_710035e8d8(follower, &from, &ai->point, &dir, &facing, flag, &point,
                                        reinterpret_cast<u32*>(&forward), 0.0f, &blocked,
                                        reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                        reinterpret_cast<u32*>(&along), &out, std::function<void()>());
                if (ok && forward != flag) {
                    track = 0x311caad248c1ec9c;
                    turn = true;
                } else {
                    track = 0x8bd0e355257db062;
                    turn = false;
                }
            }
        }
    }

    UnkReflTypeIdArg turn_mode, turn_mask;
    bool played;
    played = PlayTrack_l69bfe8(animation, track, &turn_mode, &turn_mask);
    if (turn && facer && played) {
        UnkScourgeFace_l69bfe8 face;
        const Matrix44& m = Transform_l69bfe8(self->actor);
        face.dir = MakeVector_l69bfe8(-m.m[2], -m.m[6], -m.m[10]);
        face.field_0x14 = 1;
        fn_71006f4b0c(facer, &face, 0);
    }
fail:
    self->state = 6;
}
