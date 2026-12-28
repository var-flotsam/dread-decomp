// CChozoWarriorXUltimateGrabAttack unit: works out where the ultimate grab happens. The two bodies stand at the
// edges of the path the Chozo Warrior X AI reports, the side chosen by where the owner stands; the owner's
// place is then dropped onto the navigation mesh and both are set above it by the two bodies' heights.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassChozoWarriorXUltimateGrabAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

f32 fn_7100977c88(void*, char* owner);
struct UnkWarriorAI;
f32 CChozoWarriorAIComponent_GetOffsetPathEndX(UnkWarriorAI* self);
f32 CChozoWarriorAIComponent_GetOffsetPathStartX(UnkWarriorAI* self);

// A body: its vtable slot 0x2a8 gives what its height is measured from.
struct UnkGrabBody_l4885b0 {
    void** vtable;
    char* vf_0x2a8() { return reinterpret_cast<char* (*)(UnkGrabBody_l4885b0*)>(vtable[0x2a8 / 8])(this); }
};

struct UnkGrabPlayer_l4885b0 {
    u8 pad_0x0[0x208];
    UnkGrabBody_l4885b0* body;  // 0x208
};

// The Chozo Warrior X's AI component.
struct UnkGrabAI_l4885b0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x149a4 - 0x38];
    f32 floor;  // 0x149a4

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGrabAI_l4885b0*)>(vtable[0])(this);
    }
};

// The tunables of the attack, as read here.
struct UnkGrabTunable_l4885b0 {
    u8 pad_0x0[0x30];
    f32 edge_offset;  // 0x30
};

struct UnkUltimateGrabAttack_l4885b0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// Where the two bodies stand for the grab.
struct UnkUltimateGrabPlace_l4885b0 {
    bool active;
    bool snap;
    Vector3 origin;           // 0x4
    Vector3 start;            // 0x10
    Vector3 ground;           // 0x1c
    Vector3 base;             // 0x28
    Vector3 player_position;  // 0x34
    Vector3 player_right;     // 0x40
    Vector3 position;         // 0x4c
    Vector3 right;            // 0x58
};
static_assert(__builtin_offsetof(UnkUltimateGrabPlace_l4885b0, right) == 0x58, "layout");

struct UnkGrabSweepPoint_l4885b0 {
    f32 x;
    f32 y;
};

// A sweep over the navigation mesh's plane: its ends and the step from one to the other.
struct UnkGrabSweep_l4885b0 {
    UnkGrabSweepPoint_l4885b0 from;
    UnkGrabSweepPoint_l4885b0 to;
    UnkGrabSweepPoint_l4885b0 step;

    // Straight down from `start`, `depth` long.
    UnkGrabSweep_l4885b0(const Vector3& start, f32 depth)
        : from{start.x, start.y}, to{start.x, start.y - depth}, step{to.x - from.x, to.y - from.y} {}
};

// Where a sweep meets the mesh: the cell and side crossed and the points.
struct UnkGrabSweepHit_l4885b0 {
    u16 cell;
    u8 side;
    Vector3 point;  // 0x4
    f32 field_0x10[8];

    UnkGrabSweepHit_l4885b0() : cell(0xffff), side(0xff), point(0.0f, 0.0f, 0.0f), field_0x10{} {}
};
static_assert(sizeof(UnkGrabSweepHit_l4885b0) == 0x30, "hit");

// The actor's position (the translation of its transform).
inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The attack and the place as the caller (fn_7100487bb0) lays them out.
struct UnkUltimateGrabAttack_l487bb0;
struct UnkUltimateGrabPlace_l487bb0;

void fn_71004885b0(UnkUltimateGrabAttack_l487bb0* attack, UnkUltimateGrabPlace_l487bb0* place, UnkNoArg, UnkNoArg, u32,
                   f32 reach) {
    UnkUltimateGrabAttack_l4885b0* self = reinterpret_cast<UnkUltimateGrabAttack_l4885b0*>(attack);
    UnkUltimateGrabPlace_l4885b0* out = reinterpret_cast<UnkUltimateGrabPlace_l4885b0*>(place);
    UnkGrabAI_l4885b0* ai = static_cast<UnkGrabAI_l4885b0*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_710048db44()))
        ai = nullptr;
    UnkGrabBody_l4885b0* body = static_cast<UnkGrabBody_l4885b0*>(self->owner->field_0x1f8);
    char* own_base = body ? body->vf_0x2a8() : nullptr;
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkGrabPlayer_l4885b0* player = reinterpret_cast<UnkGrabPlayer_l4885b0*>(fn_7100defcd4(g_unk_7101d47310));
    UnkGrabBody_l4885b0* player_body = player ? player->body : nullptr;
    char* player_base = player_body ? player_body->vf_0x2a8() : nullptr;
    if (!ai || !own_base || !target || !player_base)
        return;

    // Which side of the target the owner grabs from; up on a ledge, the side of the edge it is past.
    UnkWarriorAI* warrior = reinterpret_cast<UnkWarriorAI*>(ai);
    f32 side = self->owner->field_0x44 - target->field_0x44;
    if (ai->actor->field_0x54 > ai->floor + 50.0f) {
        f32 edge;
        CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &edge);
        if (self->owner->field_0x44 < edge) {
            side = -1.0f;
        } else {
            fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &edge);
            if (self->owner->field_0x44 > edge)
                side = 1.0f;
        }
    }

    const UnkGrabTunable_l4885b0& tunable =
        reinterpret_cast<const UnkGrabTunable_l4885b0&>(g_tunable_char_class_chozo_warrior_x_ultimate_grab_attack);
    const Vector3 offset(0.0f, 0.0f, 0.0f);
    Vector3 player_position = Position(target);
    Vector3 position;
    Vector3 right;
    Vector3 player_right;
    if (side >= 0.0f) {
        player_position.x = CChozoWarriorAIComponent_GetOffsetPathStartX(warrior) + tunable.edge_offset;
        out->player_position = player_position + offset;
        position = Position(target);
        position.x = CChozoWarriorAIComponent_GetOffsetPathEndX(warrior) - tunable.edge_offset;
        player_right = Vector3(1.0f, 0.0f, 0.0f);
        right = Vector3(-1.0f, 0.0f, 0.0f);
    } else {
        player_position.x = CChozoWarriorAIComponent_GetOffsetPathEndX(warrior) - tunable.edge_offset;
        out->player_position = player_position + offset;
        position = Position(target);
        position.x = CChozoWarriorAIComponent_GetOffsetPathStartX(warrior) + tunable.edge_offset;
        player_right = Vector3(-1.0f, 0.0f, 0.0f);
        right = Vector3(1.0f, 0.0f, 0.0f);
    }
    const Vector3 origin = position + offset;
    out->position = origin;
    out->origin = origin;
    out->start = origin;
    out->player_right = player_right;
    out->right = right;
    out->active = true;
    out->base = origin;

    UnkGrabSweep_l4885b0 down(origin, 10000.0f);
    UnkGrabSweepHit_l4885b0 hit;
    if (!fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&down), reinterpret_cast<Result*>(&hit),
                       60.0f, 0, -1.0f))
        return;
    out->ground = hit.point;
    out->base = hit.point;
    const Vector3 own_lift(0.0f, fn_7100977c88(body, own_base), 0.0f);
    const Vector3 player_lift(0.0f, fn_7100977c88(player_body, player_base), 0.0f);
    out->position = out->base + own_lift;
    out->player_position = out->base + player_lift + out->right * reach;
}
