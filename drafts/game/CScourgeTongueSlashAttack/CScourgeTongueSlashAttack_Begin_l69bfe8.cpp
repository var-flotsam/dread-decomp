// CScourgeTongueSlashAttack's unit (tools/tu_map.py unit 1031): starts the attack. When the flat distance check
// holds it plays the slash track and keeps the aim; otherwise it picks a turn track from the AI's target point
// and the movement's side, and asks the actor's +0x298 to face away. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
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
using base::reflection::UnkReflTypeIdArg;

struct UnkScourgeSlash_b0115;
bool CScourgeTongueSlashAttack_CheckWithFlatDistanceToTarget(UnkScourgeSlash_b0115* self, bool check, void* a, void* b);
struct UnkScourgeAI_sca;
bool fn_71006a07e0(UnkScourgeAI_sca* self);
struct CScourgeAIComponent;
bool fn_71006a0884(CScourgeAIComponent* self);
bool fn_71006a1238(char* p0, char* p1, char* p2, char* p3, char* p4);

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
    f32 dir[3];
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
        __builtin_memset(dir, 0, 13);
        field_0x1c = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

inline const base::reflection::UnkReflZeroWord& ScourgeMaskZero_l69bfe8() {
    static base::reflection::UnkReflZeroWord s_value asm("g_unk_7101d57cc8");
    return s_value;
}

inline u32 ScourgeDefaultMask_l69bfe8() {
    static u32 s_mask asm("g_unk_7101d57cb8") = ~ScourgeMaskZero_l69bfe8().value & 0xff;
    return s_mask;
}

inline bool PlayTrack_l69bfe8(void* animation, u64 track, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = ScourgeDefaultMask_l69bfe8();
    return CAnimationComponent_SendActionToTrack(animation, track, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                                 &g_anim_time_ref_start, mask);
}

inline UnkScourgeMoveState_l69bfe8* MoveState_l69bfe8(UnkScourgeMovement_l69bfe8* movement) {
    return fn_71010cc3a4(movement) == 1 ? &movement->state : nullptr;
}

inline bool Near_l69bfe8(f32 v, f32 center) {
    return v <= center + 5.0f && center - 5.0f <= v;
}

// Whether a point is within 5 of the actor (of the movement's state point, on the ground, when it has one).
inline bool AtTarget_l69bfe8(UnkActor* actor, UnkScourgeMovement_l69bfe8* movement, const CVector3D* target) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    if (fn_71010cc3a4(movement) == 1) {
        UnkScourgeMoveState_l69bfe8* state = MoveState_l69bfe8(movement);
        z = 0.0f;
        x = state->x;
        y = state->y;
    }
    return Near_l69bfe8(target->x, x) && Near_l69bfe8(target->y, y) && Near_l69bfe8(target->z, z);
}

void fn_710069bfe8(UnkScourgeSlashAttack_l69bfe8* self) {
    UnkScourgeAI_l69bfe8* ai = static_cast<UnkScourgeAI_l69bfe8*>(self->actor->field_0x240);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710069ef44()))
        ai = nullptr;
    UnkActor* actor = self->actor;
    void* animation = actor->field_0x220;
    UnkScourgeMovement_l69bfe8* movement = static_cast<UnkScourgeMovement_l69bfe8*>(actor->field_0x218);
    void* facer = actor->field_0x298;

    f32 angle = 0.0f;
    f32 distance = -1.0f;
    if (!CScourgeTongueSlashAttack_CheckWithFlatDistanceToTarget(reinterpret_cast<UnkScourgeSlash_b0115*>(self), true,
                                                                 &angle, &distance))
        goto pick_turn;

    // Declared past the jump above (no lifetime markers): every request keeps a stack slot of its own.
    UnkReflTypeIdArg slash_mode, slash_mask;
    bool side, found;
    CVector3D target;
    CVector2D point;
    u32 forward;
    bool blocked;
    s32 edge_from, edge_to;
    f32 along;
    CVector2D from;
    CVector3D pos;
    CVector2D dir, facing;
    CVector3D axis;
    UnkReflTypeIdArg turn_mode, turn_mask;
    u64 track;
    bool turn;

    if (animation && PlayTrack_l69bfe8(animation, 0x9126a66214e9f4e6, &slash_mode, &slash_mask)) {
        self->angle = angle;
        self->distance = distance;
        self->state = 1;
        return;
    }
    self->state = 6;
    return;

pick_turn:
    if (!ai || !animation || !movement) {
        self->state = 6;
        return;
    }

    if (fn_71006a07e0(reinterpret_cast<UnkScourgeAI_sca*>(ai)) &&
        fn_71006a0884(reinterpret_cast<CScourgeAIComponent*>(ai))) {
        track = 0x0e3f22fc261476ea;
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
        if (fn_71010cc3a4(movement) == 1)
            MoveState_l69bfe8(movement);
        turn = false;
    } else {
        side = movement->side;
        found = true;
        target = {ai->point.x, ai->point.y, 0.0f};
        if (!fn_71006a1238(reinterpret_cast<char*>(ai->field_0x14750), reinterpret_cast<char*>(self->actor),
                           reinterpret_cast<char*>(&found), reinterpret_cast<char*>(&target),
                           reinterpret_cast<char*>(&side))) {
            turn = false;
            track = ~0ull;
        } else if (found && AtTarget_l69bfe8(self->actor, movement, &target)) {
            track = 0x0e3f22fc261476ea;
            turn = false;
        } else {
            if (!found) {
                turn = side != movement->side;
            } else {
                bool flag = movement->side;
                point = {0.0f, 0.0f};
                edge_from = -1;
                edge_to = -1;
                along = -1.0f;
                UnkAIPathSearchOut out;
                UnkActor* owner = self->actor;
                pos = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
                fn_710007b430(&from, &pos);
                fn_710007b430(&dir, &movement->dir);
                const base::math::Matrix44& m =
                    fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
                axis = {m.m[2], m.m[6], m.m[10]};
                fn_710007b430(&facing, &axis);
                bool ok = fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(ai->follower), &from, &ai->point, &dir,
                                        &facing, flag, &point, &forward, 0.0f, &blocked,
                                        reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                        reinterpret_cast<u32*>(&along), &out, std::function<void()>());
                turn = ok && static_cast<u8>(forward) != flag;
            }
            track = turn ? 0x311caad248c1ec9c : 0x8bd0e355257db062;
        }
    }

    bool played = PlayTrack_l69bfe8(animation, track, &turn_mode, &turn_mask);
    if (facer && turn && played) {
        UnkScourgeFace_l69bfe8 face;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
        face.dir[0] = -m.m[2];
        face.dir[1] = -m.m[6];
        face.dir[2] = -m.m[10];
        face.field_0x14 = 1;
        fn_71006f4b0c(facer, &face, 0);
    }
    self->state = 6;
}
